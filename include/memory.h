// include/memory.h

#ifndef MEMORY_H
#define MEMORY_H

#include "common.h"

size_t load_hex_file(
    const char *filename,
    uint32_t instructions[]);

#endif
