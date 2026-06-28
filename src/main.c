#include "../include/memory.h"
#include "../include/decoder.h"

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s file.hex\n", argv[0]);
        return 1;
    }

    uint32_t instructions[MAX_INSTRUCTIONS];

    size_t count = load_hex_file(argv[1], instructions);

    printf("Loaded %zu instructions\n", count);

    for (size_t i = 0; i < count; i++)
    {
        DecodedInstruction d;

        decode_instruction(instructions[i], &d);

        if (!d.valid)
        {
            printf(
                "0x%08X %08X UNKNOWN\n",
                (unsigned)(i * 4),
                instructions[i]
            );
            continue;
        }

        switch (d.opcode)
        {
            /* R-Type */
            case 0x33:
                printf(
                    "0x%08X %08X %-5s x%d, x%d, x%d\n",
                    (unsigned)(i * 4),
                    instructions[i],
                    d.mnemonic,
                    d.rd,
                    d.rs1,
                    d.rs2
                );
                break;

            /* I-Type Arithmetic */
            case 0x13:
                printf(
                    "0x%08X %08X %-5s x%d, x%d, %d\n",
                    (unsigned)(i * 4),
                    instructions[i],
                    d.mnemonic,
                    d.rd,
                    d.rs1,
                    d.imm
                );
                break;

            /* I-Type Loads */
            case 0x03:
                printf(
                    "0x%08X %08X %-5s x%d, %d(x%d)\n",
                    (unsigned)(i * 4),
                    instructions[i],
                    d.mnemonic,
                    d.rd,
                    d.imm,
                    d.rs1
                );
                break;
            /* S-type load */
            case 0x23:
                printf(
                    "0x%08X %08X %-5s x%d, %d(x%d)\n",
                    (unsigned)(i * 4),
                    instructions[i],
                    d.mnemonic,
                    d.rs2,
                    d.imm,
                    d.rs1
                );
                break;
	    /* B-type */
	    case 0x63:
                printf(
                    "0x%08X %08X %-5s x%d, x%d, %d\n",
                    (unsigned)(i * 4),
                    instructions[i],
                    d.mnemonic,
                    d.rs1,
                    d.rs2,
                    d.imm
                );
                break;
            /* u type */
            case 0x37:    /* LUI */
            case 0x17:    /* AUIPC */
                printf(
                    "0x%08X %08X %-5s x%d, 0x%08X\n",
                    (unsigned)(i * 4),
                    instructions[i],
                    d.mnemonic,
        	    d.rd,
        	    (unsigned)d.imm
    	        );
                break;

            /* j type */
            case 0x6F:
                printf(
                    "0x%08X %08X %-5s x%d, %d\n",
                    (unsigned)(i * 4),
                    instructions[i],
                    d.mnemonic,
                    d.rd,
                    d.imm
                );
                break;
          /* i type jump */ 
           case 0x67:
            printf(
                    "0x%08X %08X %-5s x%d, %d(x%d)\n",
                    (unsigned)(i * 4),
                    instructions[i],
                    d.mnemonic,
                    d.rd,
                    d.imm,
                    d.rs1
                );
                break;
            /* Future instruction types */
            default:
                printf(
                    "0x%08X %08X %s\n",
                    (unsigned)(i * 4),
                    instructions[i],
                    d.mnemonic
                );
                break;
        }
    }

    return 0;
}
