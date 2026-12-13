#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// char *generate_solution(int start_pos,const char *initial_seed,int pass_length){
//     const size_t buffer_length = start_pos + pass_length + 1 + 1;
//     char seed_buffer[buffer_length];
//     size_t buffer_index = 1;
//     // Populate initial_seed to seed array in loop
//     int initial_length = strlen(initial_seed);
//     for(int i = 0;i<initial_length;i++){
//         seed_buffer[buffer_index] = initial_seed[i];
//         buffer_index++;
//     }
//     int n=1;
//     // for(int i=1;i<buffer_index;i++){
//     //     printf("%c",seed_buffer[i]);
//     // }
//     while(buffer_index < buffer_length - 1){
//         int window_start_index = n;
//         int window_end_index = window_start_index + n - 1;
//         for(;window_end_index>=window_start_index;window_end_index--){
//             if(buffer_index >= buffer_length - 1){
//                 break;
//             }
//             char c = seed_buffer[window_end_index];
//             seed_buffer[buffer_index] = c;
//             buffer_index++;
//         }
//         n++;
//     }
//     // for(int i=1;i<buffer_index;i++){
//     //     printf("%c",seed_buffer[i]);
//     // }
//     char pass[pass_length+1];
//     // printf("%c",seed_buffer[start_pos+pass_length]);
//     for(int i = start_pos;i<start_pos+pass_length;i++){
//         pass[i] = seed_buffer[i];
//         printf("%c",pass[i]);
//     }
//     // for(int i=0;i<pass_length;i++){
//     //     printf("%c",pass[i]);
//     // }
//     return pass;
// }
//
void solution(char *buffer,int n,int *buffer_index){
    int window_start_index = n;
    int window_end_index = window_start_index + n - 1;
    for(;window_end_index>=window_start_index;window_end_index--){
        char c = buffer[window_end_index];
        buffer[*buffer_index] = c;
        (*buffer_index)++;
    }
}

size_t calculate_character_index(char *seed,size_t desired_pos,size_t seed_length){
    // Initial sanity check
    if (desired_pos <= seed_length) {
            return desired_pos;
        }
    // We first need to calculate n so we can calculate length of n-1.
    // This is done forming a quadratic from the formula
    // Ln-1 = seed_length + (n(n+1) / 2)
    // We can assume that our desrired_pos will be greater than the -
    // previous length of n iterations n-1. Since this is true we can state -
    // that desired_pos <= seed_length + (n(n+1) / 2).
    // This can be further reaarnged to desired_pos - seed_length <= (n(n+1) / 2)
    // If we remove the / 2 by multiplying the numerator to revove this to leave n^2 + n to match we must alter -
    // the left hand side by multiplying it by two as well giving us 2(desired_pos - seed_length) <= n^2 + n
    // To convert this to a quadratic we need three coefficients a,b and c and because -
    // our program progresses linearly in terms of increasing size and iteration by one
    // so a=1 and b=1 respectively. This leaves 2(desired_pos - seed_length) as C
    // This can then be plugged into the quadratic formula using the positive result as n will be positive.

    size_t n = (size_t)ceil((-1.0 + sqrt(1.0 + 8.0 * (desired_pos - seed_length))) / 2.0);
    // printf("N= %zu\n",n);

    // With n we can now input this to get the previous iterations length
    // Ln-1 = seed_length + (n(n+1) / 2)
    size_t prev_length = seed_length + ((n * (n - 1)) / 2 );
    // printf("N= %zu\n",prev_length);

    // To calculate the index of the desired character in the previous buffer we use -
    // this formula p = prev_length + 2n - desired_pos.
    // This formula will be repeated untill we get a position in the initial seed -
    // so desired_pos will become p for repeat iterations
    while (n > 0) {

        size_t prev_length = seed_length + (n * (n - 1)) / 2;

        if (desired_pos <= prev_length) {
            n--;
            continue;
        }

        size_t p = prev_length + (2 * n) - desired_pos;

        desired_pos = p;
        n--;
    }

    return desired_pos;
}

void print_buffer(char *buffer,int n,int buffer_index){
    printf("At n=%d buffer: ",n);
    for(int i=1;i<buffer_index;i++){
        printf("%c",buffer[i]);
    }
    printf("\n");
}

int main(void){
    FILE *file = fopen("day8_input.txt", "r");

    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    char line[100];
    char initial_seed[100];
    size_t desired_pos;
    size_t pass_length;

    while (fgets(line, sizeof(line), file)) {
        if (sscanf(line, "Seed: %99s", initial_seed) == 1) {
            continue;
        }

        if (sscanf(line, "Password start: %zu", &desired_pos) == 1) {
            continue;
        }

        if (sscanf(line, "Password length: %zu", &pass_length) == 1) {
            continue;
        }
    }

    fclose(file);

    desired_pos += 100000000000000;
    char *buffer = malloc(1000 * sizeof(char));
    int buffer_index = 1;
    for(int i = 0;i<pass_length;i++){
        size_t index = calculate_character_index(initial_seed,desired_pos,strlen(initial_seed));
        buffer[buffer_index] = initial_seed[index-1];
        buffer_index++;
        desired_pos++;
    }
    buffer[buffer_index] = '\0';
    printf("Password = %s\n", buffer + 1);
    // while(n < 10){
    //  solution(buffer,n,&buffer_index);
    //  print_buffer(buffer,n,buffer_index);
    //  n++;
    // }

    // generate_solution(1392,initial_seed,16);
}
