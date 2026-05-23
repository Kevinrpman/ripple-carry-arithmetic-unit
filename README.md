# Ripple-Carry Arithmetic Unit

A low-level C implementation of a configurable bit-width arithmetic unit supporting binary addition, subtraction, and multiplication through hardware-style ripple-carry gate logic.

## Overview

This project simulates how a CPU performs binary arithmetic at the gate level. Rather than using built-in operators, all math is implemented bit-by-bit using XOR and AND logic — mirroring the behavior of physical hardware circuits. The unit supports configurable bit widths and correctly detects signed overflow conditions.

## Features

- **Single-bit full adder** — XOR/AND gate logic for sum and carry-out
- **Single-bit full subtractor** — XOR/AND gate logic for difference and borrow-out
- **N-bit ripple-carry addition** — carry propagates from LSB to MSB across configurable widths
- **N-bit ripple-carry subtraction** — borrow propagation across configurable widths
- **Shift-and-add multiplication** — partial-product accumulation via repeated addition
- **Overflow detection** — signed overflow flagged via MSB carry-in/carry-out comparison

## Project Structure

```
ripple-carry-arithmetic-unit/
├── rcadder.c            # Core implementation (adder, subtractor, multiplier)
├── rcadder.h            # BitResult struct and function declarations
├── hw6_main.c           # Entry point: parses args, runs all three operations
├── Makefile             # Build configuration
└── hw6_test_results.txt # Expected output for 7 test cases
```

## How to Run

**Build:**
```bash
make
```

**Run (width, operand A, operand B):**
```bash
./hw6 8 0x1 0x2      # 8-bit: 1 + 2, 1 - 2, 1 * 2
./hw6 12 0x111 0x222  # 12-bit operands
```

**Output format:**
```
<addition result>
[OF] <subtraction result>    # OF prefix if overflow detected
<multiplication result>
```

## Test Cases

| Test | Width | A | B | Add | Sub | Mul |
|------|-------|---|---|-----|-----|-----|
| 1 | 8 | 0x1 | 0x1 | 00000010 | 00000000 | 00000001 |
| 2 | 8 | 0x1 | 0x2 | 00000011 | 11111111 | 00000010 |
| 3 | 8 | 0x1 | 0x81 | 10000010 | OF 10000000 | 10000001 |
| 4 | 8 | 0xFF | 0x01 | 00000000 | 11111110 | 11111111 |
| 5 | 8 | 8 | 2 | 00001010 | 00000110 | 00010000 |
| 6 | 12 | 0x111 | 0x222 | 001100110011 | 111011101111 | 011001000010 |
| 7 | 12 | 0x111 | 0x801 | 100100010010 | OF 100100010000 | 100100010001 |

## Technologies

- **Language:** C
- **Concepts:** Bitwise operations, ripple-carry propagation, two's complement overflow detection, shift-and-add multiplication
- **Build:** Make/GCC
