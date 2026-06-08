// src/memory.c

#include "../include/memory.h"

size_t load_hex_file(
    const char *filename,
    uint32_t instructions[])
{
    FILE *fp = fopen(filename, "r");

    if (!fp)
    {
        perror("fopen");
        return 0;
    }

    size_t count = 0;

    while (fscanf(fp, "%x", &instructions[count]) == 1)
    {
        count++;
    }

    fclose(fp);

    return count;
}
