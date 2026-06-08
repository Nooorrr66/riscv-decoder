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

#endif
