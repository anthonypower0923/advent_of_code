
#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include "hashmap.h"
typedef enum instruction_type {
    AT,
    FROM,
    BETWEEN
} instruction_type;

typedef struct instruction {
    char *instruction_key;
    instruction_type type;

    union {
        struct {
            int x;
            int y;
        } at;

        struct {
            int x_offset;
            int y_offset;
            char *from_key;
        } from;

        struct {
            char *a;
            char *b;
        } between;
    };
} instruction;

void free_instruction(instruction *i);

void create_instruction(char *input,hashmap *map);

void print_instruction(const instruction *i);

#endif
