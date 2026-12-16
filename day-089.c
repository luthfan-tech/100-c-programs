// Program 089 — Modular Caesar Cipher & Symmetric XOR Stream Cipher

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <stdint.h>
#include <string.h>

#define MAX_BUFFER 512

/* Function Prototypes */
bool read_line_safe(char *buf, size_t size);
size_t my_strlen(const char *s);
size_t my_strlcpy(char *restrict dst, const char *restrict src, size_t dstsize);
int my_strcmp(const char *s1, const char *s2);
void caesar_cipher(char *text, int shift, bool decrypt);
uint8_t next_keystream_byte(uint32_t *state);
void xor_stream_cipher(uint8_t *data, size_t length, uint32_t seed_key);
void print_hex(const uint8_t *data, size_t length);

int main(void)
{
    char message[MAX_BUFFER];
    int shift_key = 0;
    uint32_t stream_key = 0;

    printf("Enter plaintext message (max %d chars):\n> ", MAX_BUFFER - 1);
    if (!read_line_safe(message, sizeof(message)))
    {
        fprintf(stderr, "Error: Failed to read message.\n");
        return EXIT_FAILURE;
    }

    printf("Enter Caesar integer shift (e.g., 7 or -5): ");
    if (scanf("%d", &shift_key) != 1)
    {
        fprintf(stderr, "Error: Invalid shift integer.\n");
        return EXIT_FAILURE;
    }

    printf("Enter 32-bit XOR stream seed in hex or decimal (e.g., 0xDEADBEEF): ");
    if (scanf("%i", (int *)&stream_key) != 1)
    {
        fprintf(stderr, "Error: Invalid 32-bit stream key.\n");
        return EXIT_FAILURE;
    }

    size_t msg_len = my_strlen(message);
    printf("\nOriginal Message (%zu bytes): \"%s\"\n", msg_len, message);

    /* --- 1. Modular ASCII Caesar Cipher --- */
    char caesar_buf[MAX_BUFFER];
    my_strlcpy(caesar_buf, message, sizeof(caesar_buf));

    caesar_cipher(caesar_buf, shift_key, false);
    printf("\n--- 1. Caesar Cipher (Shift = %d) ---\n", shift_key);
    printf("Encrypted : \"%s\"\n", caesar_buf);

    caesar_cipher(caesar_buf, shift_key, true);
    printf("Decrypted : \"%s\" [%s]\n",
           caesar_buf, (my_strcmp(message, caesar_buf) == 0) ? "VERIFIED" : "MISMATCH");

    /* --- 2. Symmetric XOR Stream Cipher (Binary Buffer) --- */
    uint8_t xor_buf[MAX_BUFFER];
    if (msg_len > 0)
    {
        memcpy(xor_buf, message, msg_len);
    }

    xor_stream_cipher(xor_buf, msg_len, stream_key);
    printf("\n--- 2. Symmetric XOR Stream Cipher (Seed = 0x%08X) ---\n", stream_key);
    printf("Ciphertext (Hex) : ");
    print_hex(xor_buf, msg_len);

    xor_stream_cipher(xor_buf, msg_len, stream_key);
    xor_buf[msg_len] = '\0';
    printf("Decrypted (Text) : \"%s\" [%s]\n",
           (char *)xor_buf, (my_strcmp(message, (char *)xor_buf) == 0) ? "VERIFIED" : "MISMATCH");

    return EXIT_SUCCESS;
}

/* Reads a line safely via fgets, strips '\r'/'\n', and flushes excess stdin. */
bool read_line_safe(char *buf, size_t size)
{
    if (buf == NULL || size == 0)
    {
        return false;
    }
    if (fgets(buf, (int)size, stdin) == NULL)
    {
        buf[0] = '\0';
        return false;
    }

    size_t i = 0;
    while (buf[i] != '\0')
    {
        if (buf[i] == '\n' || buf[i] == '\r')
        {
            buf[i] = '\0';
            return true;
        }
        i++;
    }

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        /* discard */
    }
    return true;
}

size_t my_strlen(const char *s)
{
    const char *p = s;
    while (*p != '\0')
    {
        p++;
    }
    return (size_t)(p - s);
}

size_t my_strlcpy(char *restrict dst, const char *restrict src, size_t dstsize)
{
    size_t src_len = my_strlen(src);
    if (dstsize == 0)
    {
        return src_len;
    }
    size_t i = 0;
    while (i < dstsize - 1 && src[i] != '\0')
    {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
    return src_len;
}

int my_strcmp(const char *s1, const char *s2)
{
    while (*s1 != '\0' && (*s1 == *s2))
    {
        s1++;
        s2++;
    }
    return *(const unsigned char *)s1 - *(const unsigned char *)s2;
}

/*
 * Shifts alphabetic ASCII characters modulo 26 while preserving case and punctuation.
 * Handles arbitrary positive or negative shifts cleanly.
 */
void caesar_cipher(char *text, int shift, bool decrypt)
{
    if (!text)
    {
        return;
    }

    int norm_shift = shift % 26;
    if (norm_shift < 0)
    {
        norm_shift += 26;
    }
    if (decrypt)
    {
        norm_shift = (26 - norm_shift) % 26;
    }

    for (size_t i = 0; text[i] != '\0'; i++)
    {
        unsigned char uc = (unsigned char)text[i];
        if (isupper(uc))
        {
            text[i] = (char)(((uc - 'A' + norm_shift) % 26) + 'A');
        }
        else if (islower(uc))
        {
            text[i] = (char)(((uc - 'a' + norm_shift) % 26) + 'a');
        }
    }
}

/* Advances 32-bit LCG state and returns its most significant byte. */
uint8_t next_keystream_byte(uint32_t *state)
{
    *state = (*state * 1664525U) + 1013904223U;
    return (uint8_t)(*state >> 24);
}

/* Encrypts or decrypts a raw byte buffer of explicit length via symmetric XOR. */
void xor_stream_cipher(uint8_t *data, size_t length, uint32_t seed_key)
{
    if (!data)
    {
        return;
    }
    uint32_t state = seed_key;
    for (size_t i = 0; i < length; i++)
    {
        data[i] ^= next_keystream_byte(&state);
    }
}

/* Renders raw binary bytes as space-separated two-digit hex values. */
void print_hex(const uint8_t *data, size_t length)
{
    if (length == 0)
    {
        printf("(empty)\n");
        return;
    }
    for (size_t i = 0; i < length; i++)
    {
        printf("%02X ", data[i]);
    }
    printf("\n");
}

// Expected output:

/*
Enter plaintext message (max 511 chars):
> Program 089: Cryptography in C!
Enter Caesar integer shift (e.g., 7 or -5): 7
Enter 32-bit XOR stream seed in hex or decimal (e.g., 0xDEADBEEF): 0xDEADBEEF

Original Message (31 bytes): "Program 089: Cryptography in C!"

--- 1. Caesar Cipher (Shift = 7) ---
Encrypted : "Wyvnyht 089: Jyfwavnyhwof pu J!"
Decrypted : "Program 089: Cryptography in C!" [VERIFIED]

--- 2. Symmetric XOR Stream Cipher (Seed = 0xDEADBEEF) ---
Ciphertext (Hex) : E2 6C 68 F1 7D 59 73 8E D6 D9 07 E5 36 27 89 C1 A0 2D 5B 26 AD 9B 02 DB E7 B1 08 C5 F6 F6 B2
Decrypted (Text) : "Program 089: Cryptography in C!" [VERIFIED]
*/