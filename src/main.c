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

        if(d.valid)
{
    printf(
        "0x%08X %08X %-5s x%d, x%d, x%d\n",
        (unsigned)(i * 4),
        instructions[i],
        d.mnemonic,
        d.rd,
        d.rs1,
        d.rs2
    );
}
else
{
    printf(
        "0x%08X %08X UNKNOWN\n",
        (unsigned)(i * 4),
        instructions[i]
    );
}
    }

    return 0;
}
