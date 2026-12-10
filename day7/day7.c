#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#include "hashmap.h"
#include "instruction.h"

typedef struct position{
    int x;
    int y;
} position;


instruction_type get_instruction_type(char *input){
    if(strstr(input," at ") != NULL){
        return AT;
    }
    if(strstr(input," from ") != NULL){
        return FROM;
    }
    if(strstr(input," between ") != NULL){
        return BETWEEN;
    }
    return -1;
}

void free_instruction(instruction *i){
    if(i == NULL){
        return;
    }
    free(i->instruction_key);
    switch(i->type){
        case AT:
            break;
        case FROM:
            free(i->from.from_key);
            break;
        case BETWEEN:
            free(i->between.a);
            free(i->between.b);
            break;
    }
    free(i);
    return;
}

void create_instruction(char *input,hashmap *map){
    instruction_type type = get_instruction_type(input);
    if(type == -1){
        return;
    }
    instruction *i = malloc(sizeof(*i));
    if(i == NULL){
        return;
    }
    i->type = type;
    char buffer[64];
    if(sscanf(input,"%63s", buffer) != 1){
        free(i);
        return;
    }
    size_t length = strlen(buffer) + 1;
    i->instruction_key = malloc(length);
    if(i->instruction_key == NULL){
        free(i);
        return;
    }
    memcpy(i->instruction_key,buffer,length);
    switch(i->type){
        case AT:{
            int x;
            int y;
            if(sscanf(input,"%*s is at %d,%d",&x,&y) != 2){
                free_instruction(i);
                return;
            }
            i->at.x = x;
            i->at.y = y;
            break;
        }
        case FROM:{
            char from_buffer[64];
            int x_offset;
            int y_offset;
            // B is +17,-161 from A
            if(sscanf(input,"%*s is %d,%d from %63s",&x_offset,&y_offset,from_buffer) != 3){
                free_instruction(i);
                return;
            }
            i->from.x_offset = x_offset;
            i->from.y_offset = y_offset;
            size_t from_length = strlen(from_buffer) + 1;
            i->from.from_key = malloc(from_length);
            if(i->from.from_key == NULL){
                free_instruction(i);
                return;
            }
            memcpy(i->from.from_key,from_buffer,from_length);
            // if(hashmap_get(map,i->from.from_key))
            break;
        }
        case BETWEEN:{
            char a_buffer[64];
            char b_buffer[64];
            if(sscanf(input,"%*s is between %63s and %63s",a_buffer,b_buffer) != 2){
                free_instruction(i);
                return;
            }
            size_t a_length = strlen(a_buffer) + 1;
            size_t b_length = strlen(b_buffer) + 1;
            i->between.a = malloc(a_length);
            i->between.b = malloc(b_length);
            if(i->between.a == NULL || i->between.b == NULL){
                free_instruction(i);
                return;
            }
            memcpy(i->between.a,a_buffer,a_length);
            memcpy(i->between.b,b_buffer,b_length);
            break;
        }
    }
    if(hashmap_get(map,i->instruction_key) == NULL){
        hashmap_insert(map,i);
    }
}

void print_instruction(const instruction *i) {
    if (i == NULL) {
        printf("Instruction is NULL\n");
        return;
    }

    switch (i->type) {
        case AT:
            printf("%s is at %d,%d\n",
                i->instruction_key,
                i->at.x,
                i->at.y
            );
            break;

        case FROM:
            printf("%s is %d,%d from %s\n",
                i->instruction_key,
                i->from.x_offset,
                i->from.y_offset,
                i->from.from_key
            );
            break;

        case BETWEEN:
            printf("%s is between %s and %s\n",
                i->instruction_key,
                i->between.a,
                i->between.b
            );
            break;
    }
}

bool locate_shovel(char *key,hashmap *hashmap,position *pos){
    if(key == NULL){
        return false;
    }
    instruction *i = hashmap_get(hashmap,key);
    if(i == NULL){
        return false;
    }
    switch(i->type){
        case AT:{
            pos->x = i->at.x;
            pos->y = i->at.y;
            return true;
        }
        case FROM:{
            position from_pos;
            if(locate_shovel(i->from.from_key,hashmap,&from_pos) == false){
                // Flip result

            }
            pos->x = from_pos.x + i->from.x_offset;
            pos->y = from_pos.y + i->from.y_offset;
            return true;
        }
        case BETWEEN:{
            position a_pos;
            if(locate_shovel(i->between.a,hashmap,&a_pos) == false){
                return false;
            }
            position b_pos;
            if(locate_shovel(i->between.b,hashmap,&b_pos) == false){
                return false;
            }
            pos->x = (a_pos.x + b_pos.x) / 2;
            pos->y = (a_pos.y + b_pos.y) / 2;
            return true;
        }
    }
    return false;
}

int main(void){
    FILE *file = fopen("day7_input.txt", "r");

        if (file == NULL) {
            perror("Error opening file");
            return 1;
        }

        hashmap *hashmap = hashmap_create(1000);

        char function_input[256];

        while (fgets(function_input, sizeof(function_input), file) != NULL) {
            instruction *i = create_instruction(function_input);
            if(i != NULL){
                hashmap_insert(hashmap,i);
                // print_instruction(i);
            }
        }
        fclose(file);
        position pos = {.x=-1,.y=-1};
        // instruction *x_instruction = hashmap_get(hashmap,"X");
        // print_instruction(x_instruction);
        // locate_shovel("SHOVEL",hashmap,&pos);
        locate_shovel("X",hashmap,&pos);
        printf("X position = x:%d ,y:%d\n",pos.x,pos.y);
        hashmap_free(hashmap);
}
