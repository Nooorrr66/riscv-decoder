#include "../include/decoder.h"
#include <string.h>

void decode_instruction(
    uint32_t instruction,
    DecodedInstruction *decoded)
{
    memset(decoded, 0, sizeof(DecodedInstruction));

    decoded->raw = instruction;

    decoded->opcode = EXTRACT_BITS(instruction,0,7);
    decoded->rd     = EXTRACT_BITS(instruction,7,5);
    decoded->funct3 = EXTRACT_BITS(instruction,12,3);
    decoded->rs1    = EXTRACT_BITS(instruction,15,5);
    decoded->rs2    = EXTRACT_BITS(instruction,20,5);
    decoded->funct7 = EXTRACT_BITS(instruction,25,7);

    if(decoded->opcode == 0x33)
    {
        if(decoded->funct3 == 0 &&
           decoded->funct7 == 0)
        {
            strcpy(decoded->mnemonic,"add");
            decoded->valid = 1;
        }

        else if(decoded->funct3 == 0 &&
                decoded->funct7 == 0x20)
        {
            strcpy(decoded->mnemonic,"sub");
            decoded->valid = 1;
        }
    }
}
