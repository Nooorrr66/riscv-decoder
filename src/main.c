// src/main.c

#include "../include/memory.h"
#include "../include/decoder.h"

int main(int argc,char *argv[])
{
    if(argc != 2)
    {
        printf("Usage: %s file.hex\n",argv[0]);
        return 1;
    }

    uint32_t instructions[MAX_INSTRUCTIONS];

    size_t count =
        load_hex_file(argv[1],instructions);

    printf("Loaded %zu instructions\n",count);

    for(size_t i=0;i<count;i++)
    {
        DecodedInstruction d;

        decode_instruction(
            instructions[i],
            &d);

        printf(
            "0x%08X %08X %s\n",
            (unsigned)(i*4),
            instructions[i],
            d.valid ? d.mnemonic : "UNKNOWN"
        );
    }

    return 0;
}
