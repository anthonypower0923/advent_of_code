#include <stdio.h>
#include <unistd.h>



const int size = 6;
const char waypoints[size] = {'r','o','y','g','b','v'};

int char_map(char c){
    switch (c) {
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

int calculate_distance(char x, char y){
    int x_index = char_map(x);
    int y_index = char_map(y);
    if (x_index == -1 || y_index == -1){
        return 0;
    }
    if(x == y){
        // printf("Distance between previous: %c and current: %c = %d \n",x,y,6);
        return 6;
    }
    int distance = ((y_index - x_index) + size) % size;
    // printf("Distance between previous: %c and current: %c = %d \n",x,y,distance);
    return distance;
}

int main(void){
    FILE *file = fopen("day2_input.txt", "r");

    if(file == NULL){
        perror("Error opening file");
        return 1;
    }

    int value;
    size_t count = 0;

   while((value = fgetc(file)) != EOF){
        if (char_map(value) != -1){
                count++;
        }
    }
    printf("Count: %ld \n", count);

    rewind(file);

    int frequency[size] = {0};

    char current;
    char previous = 'r';
    int total_distance = 0;

    while ((current = fgetc(file)) != EOF){
        int index = char_map(current);
        if (index == -1){
            continue;
        }
        frequency[index]++;
        total_distance += calculate_distance(previous,current);
        previous = current;
    }
    printf("Initial Total: %d \n",total_distance);
    // for(int i=0;i<size;i++){
    //     printf("Frequency: %d\n", frequency[i]);
    // }
    char buffer[count+1];
    int buffer_index = 0;
    for(int i=0;i<frequency[0];i++){
        buffer[buffer_index] = 'r';
        buffer_index++;
    }
    for(int i=0;i<frequency[5];i++){
        buffer[buffer_index] = 'v';
        buffer_index++;
    }
    for(int i=0;i<frequency[4];i++){
        buffer[buffer_index] = 'b';
        buffer_index++;
    }
    for(int i=0;i<frequency[3];i++){
        buffer[buffer_index] = 'g';
        buffer_index++;
    }
    for(int i=0;i<frequency[2];i++){
        buffer[buffer_index] = 'y';
        buffer_index++;
    }
    for(int i=0;i<frequency[1];i++){
        buffer[buffer_index] = 'o';
        buffer_index++;
    }
    buffer[buffer_index] = '\0';

    previous = 'r';
    total_distance = 0;
    for(int i=0;i<buffer_index;i++){
        current = buffer[i];
        total_distance += calculate_distance(previous,current);
        previous = current;
        // printf("%c ",buffer[i]);
    }
    printf("Revised Total: %d \n",total_distance);
}
