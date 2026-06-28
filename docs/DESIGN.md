# Design Document

## Overview

The RISC-V RV32I Instruction Decoder is designed as a modular C application that reads hexadecimal machine code, decodes each instruction according to the RV32I instruction set architecture, and prints the corresponding assembly instruction.

The project separates file loading, instruction decoding, and program execution into independent modules to improve readability and maintainability.

---

## Architecture

```
Hex File
    │
    ▼
memory.c
    │
    ▼
decode_instruction()
    │
    ▼
DecodedInstruction Structure
    │
    ▼
main.c
    │
    ▼
Assembly Output
```

---

## Modules

### main.c

- Parses command-line arguments.
- Loads the input hex file.
- Calls the decoder for each instruction.
- Prints the decoded assembly output.

---

### memory.c

Responsible for:

- Opening hexadecimal files.
- Reading instructions.
- Storing instructions into memory.
- Returning the number of loaded instructions.

---

### decoder.c

Responsible for:

- Extracting instruction fields.
- Decoding opcodes.
- Decoding funct3 and funct7 values.
- Computing immediates.
- Sign extending immediates.
- Filling the DecodedInstruction structure.

---

## Instruction Decoding

The decoder supports:

- R-Type
- I-Type Arithmetic
- I-Type Load
- S-Type
- B-Type
- U-Type
- J-Type
- JALR

Each instruction is identified using:

- Opcode
- funct3
- funct7 (when required)

---

## Bit Extraction

The decoder uses the macro:

```c
EXTRACT_BITS(value, start, length)
```

to simplify field extraction from 32-bit instructions.

---

## Immediate Handling

Different instruction formats store immediate values differently.

The decoder reconstructs immediates for:

- I-Type
- S-Type
- B-Type
- U-Type
- J-Type

All signed immediates are sign-extended before use.

---

## Data Structures

The project uses a DecodedInstruction structure to store:

- opcode
- rd
- rs1
- rs2
- funct3
- funct7
- immediate
- mnemonic
- validity flag

Enums are used for opcode definitions.

---

## Design Decisions

- Modular source files improve maintainability.
- Function-like macros simplify bit extraction.
- Enums improve readability.
- Structures group decoded instruction information.
- Unknown instructions are handled safely without terminating the program.

---

## Future Improvements

Possible extensions include:

- Full RV32M instruction support
- Compressed instruction support
- Label generation for branches
- CPU execution simulator
- Pipeline visualization
