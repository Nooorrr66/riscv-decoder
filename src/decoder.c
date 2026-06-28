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

    /* I-type immediate */
    decoded->imm = sign_extend(
        EXTRACT_BITS(instruction, 20, 12),
        12
    );

    /* S-type immediate */
    uint32_t s_imm =
        (EXTRACT_BITS(instruction, 25, 7) << 5) |
        EXTRACT_BITS(instruction, 7, 5);

    s_imm = sign_extend(s_imm, 12);

    decoded->valid = 0;
    /* b-type */
    uint32_t b_imm =
        (EXTRACT_BITS(instruction, 31, 1) << 12) |
        (EXTRACT_BITS(instruction, 7, 1) << 11) |
        (EXTRACT_BITS(instruction, 25, 6) << 5) |
        (EXTRACT_BITS(instruction, 8, 4) << 1);

    b_imm = sign_extend(b_imm, 13);

    /* U-type immediate */
    uint32_t u_imm = instruction & 0xFFFFF000;
    /* J-type immediate */
    uint32_t j_imm =
        (EXTRACT_BITS(instruction, 31, 1) << 20) |
        (EXTRACT_BITS(instruction, 12, 8) << 12) |
        (EXTRACT_BITS(instruction, 20, 1) << 11) |
        (EXTRACT_BITS(instruction, 21, 10) << 1);

    j_imm = sign_extend(j_imm, 21);



    /* =========================
       R-TYPE (opcode 0x33)
       ========================= */
    if (decoded->opcode == OPCODE_OP)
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
    else if (decoded->opcode == OPCODE_OPIMM)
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

    /* =========================
       I-TYPE LOAD (0x03)
       ========================= */
    else if (decoded->opcode == OPCODE_LOAD)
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
/* =========================
   S-TYPE STORES (0x23)
   ========================= */
else if (decoded->opcode == OPCODE_STORE)
{
    decoded->imm = s_imm;

    switch (decoded->funct3)
    {
        case 0:
            strcpy(decoded->mnemonic, "sb");
            decoded->valid = 1;
            break;

        case 1:
            strcpy(decoded->mnemonic, "sh");
            decoded->valid = 1;
            break;

        case 2:
            strcpy(decoded->mnemonic, "sw");
            decoded->valid = 1;
            break;
    }
}
/* =========================
       B-TYPE (0x63)
   ========================= */
else if (decoded->opcode == OPCODE_BRANCH)
{
    decoded->imm = b_imm;

    switch (decoded->funct3)
    {
        case 0:
            strcpy(decoded->mnemonic, "beq");
            decoded->valid = 1;
            break;

        case 1:
            strcpy(decoded->mnemonic, "bne");
            decoded->valid = 1;
            break;

        case 4:
            strcpy(decoded->mnemonic, "blt");
            decoded->valid = 1;
            break;

        case 5:
            strcpy(decoded->mnemonic, "bge");
            decoded->valid = 1;
            break;

        case 6:
            strcpy(decoded->mnemonic, "bltu");
            decoded->valid = 1;
            break;

        case 7:
            strcpy(decoded->mnemonic, "bgeu");
            decoded->valid = 1;
            break;
    }
}
/* =========================
   U-TYPE (LUI, AUIPC)
   ========================= */

else if (decoded->opcode == OPCODE_LUI)
{
    decoded->imm = u_imm;
    strcpy(decoded->mnemonic, "lui");
    decoded->valid = 1;
}

else if (decoded->opcode == OPCODE_AUIPC)
{
    decoded->imm = u_imm;
    strcpy(decoded->mnemonic, "auipc");
    decoded->valid = 1;
}
/* =========================
   J-TYPE (JAL)
   ========================= */
else if (decoded->opcode == OPCODE_JAL)
{
    decoded->imm = j_imm;

    strcpy(decoded->mnemonic, "jal");
    decoded->valid = 1;
}
/* =========================
   I-TYPE JUMP (JALR)
   ========================= */
else if (decoded->opcode == OPCODE_JALR)
{
    if (decoded->funct3 == 0)
    {
        strcpy(decoded->mnemonic, "jalr");
        decoded->valid = 1;
    }
}
}
