# RISC-V RV32I Instruction Decoder

## Project Description

This project implements a command-line RISC-V RV32I instruction decoder written in C. The program reads a hexadecimal file containing 32-bit RISC-V machine instructions, decodes each instruction according to the RV32I ISA, and prints the equivalent assembly language representation.

This project was developed as part of the MEDS Module 2 assignment.

---

## Features

The decoder supports the following instruction types:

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

### I-Type Load
- LB
- LH
- LW
- LBU
- LHU

### S-Type Store
- SB
- SH
- SW

### B-Type Branch
- BEQ
- BNE
- BLT
- BGE
- BLTU
- BGEU

### U-Type
- LUI
- AUIPC

### Jump Instructions
- JAL
- JALR

Unknown instructions are safely reported as **UNKNOWN**.

---

## Project Structure

```
riscv-decoder/
├── include/
├── src/
├── test/
├── docs/
├── README.md
├── Makefile
```

---

## Build

Compile the project:

```bash
make
```

Build with debug symbols:

```bash
make debug
```

Run all test programs:

```bash
make test
```

Check memory usage:

```bash
make valgrind
```

Clean the project:

```bash
make clean
```

---

## Usage

Run the decoder using:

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

0x00000000 00500113 addi  x2, x0, 5
0x00000004 00A00193 addi  x3, x0, 10
```

---

## Author

Noor Asim
