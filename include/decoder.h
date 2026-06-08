// include/decoder.h

#ifndef DECODER_H
#define DECODER_H

#include "common.h"

typedef struct
{
    uint32_t raw;

    uint8_t opcode;
    uint8_t rd;
    uint8_t rs1;
    uint8_t rs2;

    uint8_t funct3;
    uint8_t funct7;

    int32_t imm;

    char mnemonic[16];

    int valid;

} DecodedInstruction;

void decode_instruction(
    uint32_t instruction,
    DecodedInstruction *decoded);

#endif
