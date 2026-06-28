#include "../include/decoder.h"
#include <string.h>

static int32_t sign_extend(uint32_t value, int bits)
{
    uint32_t mask = 1U << (bits - 1);
    return (value ^ mask) - mask;
}

void decode_instruction(
    uint32_t instruction,
    DecodedInstruction *decoded)
{
    memset(decoded, 0, sizeof(DecodedInstruction));

    decoded->raw = instruction;

    decoded->opcode = EXTRACT_BITS(instruction, 0, 7);
    decoded->rd     = EXTRACT_BITS(instruction, 7, 5);
    decoded->funct3 = EXTRACT_BITS(instruction, 12, 3);
    decoded->rs1    = EXTRACT_BITS(instruction, 15, 5);
    decoded->rs2    = EXTRACT_BITS(instruction, 20, 5);
    decoded->funct7 = EXTRACT_BITS(instruction, 25, 7);

    decoded->imm =
        sign_extend(
            EXTRACT_BITS(instruction, 20, 12),
            12
        );

    decoded->valid = 0;

    /* =========================
       R-TYPE (opcode 0x33)
       ========================= */
    if (decoded->opcode == 0x33)
    {
        if (decoded->funct3 == 0)
        {
            if (decoded->funct7 == 0x00)
            {
                strcpy(decoded->mnemonic, "add");
                decoded->valid = 1;
            }
            else if (decoded->funct7 == 0x20)
            {
                strcpy(decoded->mnemonic, "sub");
                decoded->valid = 1;
            }
        }

        else if (decoded->funct3 == 7)
        {
            strcpy(decoded->mnemonic, "and");
            decoded->valid = 1;
        }

        else if (decoded->funct3 == 6)
        {
            strcpy(decoded->mnemonic, "or");
            decoded->valid = 1;
        }

        else if (decoded->funct3 == 4)
        {
            strcpy(decoded->mnemonic, "xor");
            decoded->valid = 1;
        }

        else if (decoded->funct3 == 1)
        {
            strcpy(decoded->mnemonic, "sll");
            decoded->valid = 1;
        }

        else if (decoded->funct3 == 5)
        {
            if (decoded->funct7 == 0x00)
            {
                strcpy(decoded->mnemonic, "srl");
                decoded->valid = 1;
            }
            else if (decoded->funct7 == 0x20)
            {
                strcpy(decoded->mnemonic, "sra");
                decoded->valid = 1;
            }
        }

        else if (decoded->funct3 == 2)
        {
            strcpy(decoded->mnemonic, "slt");
            decoded->valid = 1;
        }

        else if (decoded->funct3 == 3)
        {
            strcpy(decoded->mnemonic, "sltu");
            decoded->valid = 1;
        }
    }

    /* =========================
       I-TYPE ARITHMETIC (0x13)
       ========================= */
    else if (decoded->opcode == 0x13)
    {
        if (decoded->funct3 == 0)
        {
            strcpy(decoded->mnemonic, "addi");
            decoded->valid = 1;
        }

        else if (decoded->funct3 == 7)
        {
            strcpy(decoded->mnemonic, "andi");
            decoded->valid = 1;
        }

        else if (decoded->funct3 == 6)
        {
            strcpy(decoded->mnemonic, "ori");
            decoded->valid = 1;
        }

        else if (decoded->funct3 == 4)
        {
            strcpy(decoded->mnemonic, "xori");
            decoded->valid = 1;
        }

        else if (decoded->funct3 == 2)
        {
            strcpy(decoded->mnemonic, "slti");
            decoded->valid = 1;
        }

        else if (decoded->funct3 == 3)
        {
            strcpy(decoded->mnemonic, "sltiu");
            decoded->valid = 1;
        }

        else if (decoded->funct3 == 1)
        {
            strcpy(decoded->mnemonic, "slli");
            decoded->valid = 1;
        }

        else if (decoded->funct3 == 5)
        {
            if (decoded->funct7 == 0x00)
            {
                strcpy(decoded->mnemonic, "srli");
                decoded->valid = 1;
            }
            else if (decoded->funct7 == 0x20)
            {
                strcpy(decoded->mnemonic, "srai");
                decoded->valid = 1;
            }
        }
    }
    else if (decoded->opcode == 0x03)
{
    if (decoded->funct3 == 0)
    {
 	       strcpy(decoded->mnemonic, "lb");
        decoded->valid = 1;
    }

    else if (decoded->funct3 == 1)
    {
        strcpy(decoded->mnemonic, "lh");
        decoded->valid = 1;
    }

    else if (decoded->funct3 == 2)
    {
        strcpy(decoded->mnemonic, "lw");
        decoded->valid = 1;
    }

    else if (decoded->funct3 == 4)
    {
        strcpy(decoded->mnemonic, "lbu");
        decoded->valid = 1;
    }

    else if (decoded->funct3 == 5)
    {
        strcpy(decoded->mnemonic, "lhu");
        decoded->valid = 1;
    }
}
}
