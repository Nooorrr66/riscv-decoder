# Design Overview

## Decoder Workflow

1. Load hexadecimal instructions from a file.
2. Extract instruction fields using bit manipulation.
3. Identify the opcode.
4. Decode the instruction based on opcode, funct3, and funct7.
5. Store decoded information in a DecodedInstruction structure.
6. Print the corresponding assembly instruction.

---

## Bit Extraction

The decoder uses the EXTRACT_BITS macro to isolate instruction fields.

Example:

```c
EXTRACT_BITS(instruction, 7, 5)
```

extracts the destination register (rd).

---

## Sign Extension

I-type immediates are sign-extended using a helper function before printing.

---

## Current Instruction Support

- R-Type
- I-Type Arithmetic
- I-Type Loads

Future work includes:

- Stores
- Branches
- Jumps
- Upper Immediate Instructions
