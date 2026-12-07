#include <stdio.h>
#include <ctype.h>
#include <regex.h>
#include <stdbool.h>
#include <stdlib.h>

typedef enum instruction_type{
    APPEND,
    DIVIDE,
    MULTIPLY,
    BACKSPACE,
    OCTAL,
    REPLACE
} instruction_type;

typedef unsigned long long u_ll;

u_ll results[10000];
int results_counter = 0;

bool matches_regex(const char *str, const char *pattern) {
    regex_t regex;

    regcomp(&regex, pattern, REG_EXTENDED);
    bool match = regexec(&regex, str, 0, NULL, 0) == 0;

    regfree(&regex);
    return match;
}

u_ll append_digit(u_ll integer,const char *instruction){
    int digit = 0;
    for (int i = 0; instruction[i] != '\0'; i++) {
        if (isdigit((unsigned char)instruction[i])) {
            digit = instruction[i] - '0';
            break;
        }
    }
    int result = (integer * 10) + digit;
    return result;
}

u_ll backspace(u_ll integer){
    if(integer < 10){
        return 0;
    }
    return integer / 10;
}

u_ll octal(u_ll integer){
    u_ll octal = 0;
    int multiplier = 1;

    while (integer > 0) {
        octal += (integer % 8) * multiplier;
        integer /= 8;
        multiplier *= 10;
    }
    return octal;
}

u_ll divide(u_ll integer, const char *instruction){
    if(integer == 0){
        return 0;
    }
    int digit = 0;
    for (int i = 0; instruction[i] != '\0'; i++) {
        if (isdigit((unsigned char)instruction[i])) {
            digit = instruction[i] - '0';
            break;
        }
    }
    if(digit == 0){
        return 0;
    }
    return integer / digit;
}

u_ll multiply(u_ll integer, const char *instruction){
    if(integer == 0){
        return 0;
    }
    int digit = 0;
    for (int i = 0; instruction[i] != '\0'; i++) {
        if (isdigit((unsigned char)instruction[i])) {
            digit = instruction[i] - '0';
            break;
        }
    }
    return integer * digit;
}

u_ll replacement(u_ll integer,const char *instruction){
    int look_for = -1;
    int replacement = -1;
    for (int i = 0; instruction[i] != '\0'; i++) {
        if (isdigit((unsigned char)instruction[i])) {
            if(look_for == -1){
                look_for = instruction[i] - '0';
                continue;
            }
            if(replacement == -1){
                replacement = instruction[i] - '0';
                break;
            }
        }
    }
    if (integer == 0) {
        return (look_for == 0) ? replacement : 0;
    }
    // printf("Look for: %d , Replacement: %d\n",look_for,replacement);
    int result = 0;
    int multiplier = 1;

    while (integer > 0) {
        int digit = integer % 10;

        if (digit == look_for) {
            digit = replacement;
        }

        result += digit * multiplier;
        multiplier *= 10;
        integer /= 10;
    }
    return result;
}

instruction_type parse_instruction(const char *instruction){
    if (matches_regex(instruction, "^\\[[0-9]+->[0-9]+\\]$")) {
        return REPLACE;
    }
    else if (matches_regex(instruction,"^\\[[0-9]+\\]$")) {
        return APPEND;
    }
    else if (matches_regex(instruction, "^\\[\\*[0-9]+\\]$")) {
        return MULTIPLY;
    }
    else if (matches_regex(instruction, "^\\[/[0-9]+\\]$")) {
        return DIVIDE;
    }
    else if (matches_regex(instruction, "^\\[oct\\]$")) {
        return OCTAL;
    }
    else if (matches_regex(instruction, "^\\[bksp\\]$")) {
        return BACKSPACE;
    }
    return -1;
}

void dfs(int num_instructions,instruction_type types[num_instructions],const char *instructions[num_instructions],u_ll integer,int completed_instructions){
    // Check if new solution, update total.
    // printf("Current integer: %llu , Completed instructions: %d\n",integer,completed_instructions);
    bool present = false;
    for(int i=0;i<results_counter;i++){
        if(results[i] == integer){
            present = true;
            // printf("Solution already exists\n");
            return;
        }
    }
    if(present == false){
        results[results_counter] = integer;
        // printf("Added solution: %llu\n",integer);
        results_counter++;
    }
    for(int i=0;i<num_instructions;i++){
        u_ll r = 0;
        int ci = 0;
        char *instr;
        instruction_type current_instruction_type = types[i];
        const char *current_instruction = instructions[i];

        switch(current_instruction_type){
            case APPEND:{
                r = append_digit(integer,current_instruction);
                instr = "Append";
                break;
                }
            case MULTIPLY:{
                r = multiply(integer,current_instruction);
                instr = "Multiply";
                break;
                }
            case DIVIDE:{
                r = divide(integer,current_instruction);
                instr = "Divide";
                break;
                }
            case OCTAL:{
                r = octal(integer);
                instr = "Octal";
                break;
                }
            case REPLACE:{
                r = replacement(integer,current_instruction);
                instr = "Replace";
                break;
                }
            case BACKSPACE:{
                r = backspace(integer);
                instr = "Backspace";
                break;
                }
            default:
                return;
        }
        if(r <= 9999){
            // printf("%s , Prev: %llu , Curr: %llu\n",instr,integer,r);
            ci = completed_instructions + 1;
            dfs(num_instructions,types,instructions,r,ci);
        }
    }
}

int main(void){
    const int num_instructions = 9;
    const char *instructions[num_instructions] = {
        "[0->7]",
        "[/2]",
        "[1]",
        "[*8]",
        "[1->9]",
        "[oct]",
        "[*7]",
        "[bksp]",
        "[3]"
    };
    // const int num_instructions = 3;
    // const char *instructions[num_instructions] = {
    //     "[0->7]",
    //     "[1]",
    //     "[*8]"
    // };


    int instructions_length = sizeof(instructions) / sizeof(instructions[0]);

    instruction_type types[num_instructions];

    for(int i=0;i<instructions_length;i++){
        instruction_type t = parse_instruction(instructions[i]);
        types[i] = t;
    }
    u_ll integer = 0;
    int completed_instructions = 0;
    for(int i=0;i<instructions_length;i++){
        dfs(num_instructions,types,instructions,integer,completed_instructions);
    }
    u_ll sum = 0;
    for(int i=0;i<results_counter;i++){
        sum += results[i];
        // printf("Result: %llu\n",results[i]);
    }
    printf("Sum: %llu\n",sum);
    return 0;
}
