#include <stdio.h>
#include <string.h>
#include <stdbool.h>

int map_colour_to_index(char colour){
    switch (colour){
        case 'r':
            return 0;
        case 'o':
            return 1;
        case 'y':
            return 2;
        case 'g':
            return 3;
        case 'b':
            return 4;
        case 'v':
            return 5;
        default:
            return -1;
    }
}

bool check_valid_subsequence(char *instruction,int instruction_length,int seq_window_length){
    // printf("Seq window length: %d\n",seq_window_length);
    int window_start = 0;
    // printf("Start index: %d , End index: %d\n",window_start,window_end);
    char seq_window[seq_window_length];
    memcpy(seq_window,&instruction[window_start],seq_window_length * sizeof(char));
    for(int i = 0;i<instruction_length;i+=seq_window_length){
        int seq_window_index = 0;
        int instruction_index = i;
        // printf("Index: %d , Window index: %d , Sequence window length: %d , Instruction length: %d\n",instruction_index,seq_window_index,seq_window_length,instruction_length);
        while(seq_window_index < seq_window_length && instruction_index < instruction_length){
            char seq_window_char = seq_window[seq_window_index];
            char instruction_char = instruction[instruction_index];
            // printf("Char window: %c , Char instrucution: %c \n",seq_window_char,instruction_char);
            if(seq_window_char == '?' && instruction_char != '?'){
                seq_window[seq_window_index] = instruction_char;
            }
            else if((seq_window_char != '?' && instruction_char != '?') && seq_window_char != instruction_char){
                return false;
            }
            seq_window_index++;
            instruction_index++;
        }
    }
    return true;
}

int shortest_valid_subsequence(char *instruction){
    int instruction_length = strlen(instruction);
    char colour_frequency[6] = {0};
    int unique_char = 0;
    for(int i=0;i<instruction_length;i++){
        int index = map_colour_to_index(instruction[i]);
        if(index != -1 && colour_frequency[index] == 0){
            unique_char++;
            colour_frequency[index]++;
        }
    }
    // Repeating subsequence calculation.
    int seq_window_length = (unique_char >= 1) ? unique_char : 1;
    while(!check_valid_subsequence(instruction,instruction_length,seq_window_length)){
        seq_window_length++;
    }
    return seq_window_length;
}

int main(void){
    int result = 0;
    FILE *file = fopen("day4_input.txt", "r");

    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    char input[100000];
    size_t length = 0;
    int ch;

    while ((ch = fgetc(file)) != EOF) {
        if (ch != '\n' && ch != '\r') {
            input[length++] = (char)ch;
        }
    }

    input[length] = '\0';

    result = shortest_valid_subsequence(input);

    fclose(file);
    // char *instruction = "r??????";
    // int result = shortest_valid_subsequence(instruction);
    printf("%d\n",result);
    return 0;
}
