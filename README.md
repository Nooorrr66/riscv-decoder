# RISC-V RV32I Instruction Decoder
creating merge more merge
## Project Description

This project implements a command-line RISC-V RV32I instruction decoder written in C.

The decoder reads a hexadecimal file containing 32-bit RISC-V machine instructions and converts each instruction into human-readable assembly language.

The project is part of the MEDS Module 2 Grand Assignment and demonstrates C programming concepts such as:

- Bit manipulation
- Structures
- Enums
- Macros
- File handling
- Modular programming

---

## Current Features

### Supported Instruction Types

### R-Type

- ADD
- SUB
- AND
- OR
- XOR
- SLL
- SRL
- SRA
- SLT
- SLTU

### I-Type Arithmetic

- ADDI
- ANDI
- ORI
- XORI
- SLTI
- SLTIU
- SLLI
- SRLI
- SRAI

### I-Type Loads

- LB
- LH
- LW
- LBU
- LHU

---

## Project Structure

```
riscv-decoder/
├── include/
├── src/
├── test/
├── docs/
├── Makefile
└── README.md
```

---

## Build

```bash
make
```

---

## Run

```bash
./bin/riscv-decoder test/programs/r_type.hex
```

or

```bash
./bin/riscv-decoder test/programs/i_type.hex
```

---

## Example Output

```
Loaded 2 instructions

0x00000000 003100B3 add   x1, x2, x3
0x00000004 403100B3 sub   x1, x2, x3
```

---

## Technologies

- C11
- GCC
- Makefile
- Git

---

## Author

Noor Asim
