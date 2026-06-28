// include/common.h
#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define INSTRUCTION_SIZE 4
#define MAX_INSTRUCTIONS 1024

#define EXTRACT_BITS(value,start,len) \
    (((value) >> (start)) & ((1U << (len)) - 1))

typedef enum
{
    OPCODE_LOAD   = 0x03,
    OPCODE_OPIMM  = 0x13,
    OPCODE_AUIPC  = 0x17,
    OPCODE_STORE  = 0x23,
    OPCODE_OP     = 0x33,
    OPCODE_LUI    = 0x37,
    OPCODE_BRANCH = 0x63,
    OPCODE_JALR   = 0x67,
    OPCODE_JAL    = 0x6F
} Opcode;
typedef enum
{
    ALU_ADD,
    ALU_SUB,
    ALU_AND,
    ALU_OR,
    ALU_XOR,
    ALU_SLL,
    ALU_SRL,
    ALU_SRA,
    ALU_SLT,
    ALU_SLTU
} ALUOperation;
#endif
