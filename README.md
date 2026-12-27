# 100 C Programs

A progressive C programming practice repository covering fundamentals, control flow, patterns, functions, recursion, arrays, matrices, string algorithms, file I/O, CLI utilities, and a mini database capstone (**100 / 100 programs completed**, `day-001.c` through `day-100.c`).

---

## Topics & Progress

| Range | Topic Area | Status |
|---|---|---|
| `day-001.c` – `day-010.c` | Basics, `printf`, variables, `sizeof`, constants, ASCII, escape sequences | Done |
| `day-011.c` – `day-020.c` | `scanf` input, arithmetic calculators, unit/time converters, type casting | Done |
| `day-021.c` – `day-030.c` | Conditionals (`if`/`else`, `switch-case`), slab billing, ATM menu simulator | Done |
| `day-031.c` – `day-040.c` | Loops (`for`, `while`, `do-while`), factorial, Fibonacci, prime, GCD/LCM, Armstrong | Done |
| `day-041.c` – `day-050.c` | Pattern printing (pyramids, diamonds, Floyd's, Pascal's, hourglass, butterfly, hollow square) | Done |
| `day-051.c` – `day-060.c` | Functions, call by value/reference, recursion, base conversion, `nCr`/`nPr` | Done |
| `day-061.c` – `day-070.c` | 1D arrays, linear/binary search, sorting, Kadane's algorithm, Dutch National Flag, dynamic buffers | Done |
| `day-071.c` – `day-080.c` | 2D matrices (multiplication, transpose, spiral traversal, 90° rotation, staircase search, COO sparse matrix) | Done |
| `day-081.c` – `day-090.c` | Safe string I/O, manual `<string.h>` primitives, palindrome/anagram, `strstr`, RLE, `strtoll`/`lltoa`, Caesar/XOR ciphers, dynamic `StringBuffer` workbench | Done |
| `day-091.c` – `day-100.c` | Text file I/O (`wc` clone), binary block-buffered copy, binary `struct` serialization (`fseek`), CSV parser/exporter, `getopt_long` CLI parser, hexdump utility, INI config parser, timestamped logger, process-safe log analyzer, and mini database capstone | Done |

---

## Tech Stack

- **Language:** C (Standard Library: `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<ctype.h>`, `<limits.h>`, `<stdbool.h>`, `<math.h>`)
- **Compiler:** GCC / Clang / MinGW-w64

---

## Setup & Run

1. **Clone the repository:**

   ```bash
   git clone https://github.com/luthfan-tech/100-c-programs.git
   cd 100-c-programs
   ```

2. **Compile and run any program:**

   ```bash
   gcc day-001.c -o day-001
   ./day-001
   ```

   On Windows PowerShell (MinGW):

   ```powershell
   gcc day-001.c -o day-001.exe
   .\day-001.exe
   ```

   For programs that use `<math.h>` (e.g., `day-017.c`, `day-025.c`), link the math library on Linux/macOS with `-lm`:

   ```bash
   gcc day-025.c -o day-025 -lm
   ./day-025
   ```

---

## Project Structure

```text
100-c-programs/
├── .gitignore
├── README.md
├── day-001.c
├── day-002.c
├── ...
└── day-100.c
```
