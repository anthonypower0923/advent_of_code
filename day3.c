#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>


int square_count = 0;

typedef struct coridinate{
    int row;
    int col;
} cordinate;


char **load_grid(char *filename, int *rows, int *cols) {
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        perror("File error");
        return NULL;
    }

    char **grid = NULL;
    char line[1024];

    *rows = 0;
    *cols = 0;

    while (fgets(line, sizeof(line), file)) {
        int len = 0;

        while (line[len] != '\0' && line[len] != '\n' && line[len] != '\r')
            len++;

        if (len == 0) continue;

        if (*cols == 0)
            *cols = len;

        char **temp = realloc(grid, (*rows + 1) * sizeof(char *));

        if (temp == NULL) {
            free(grid);
            fclose(file);
            return NULL;
        }

        grid = temp;
        grid[*rows] = malloc(*cols * sizeof(char));

        if (grid[*rows] == NULL) {
            for (int i = 0; i < *rows; i++)
                free(grid[i]);

            free(grid);
            fclose(file);
            return NULL;
        }

        for (int i = 0; i < *cols; i++)
            grid[*rows][i] = line[i];

        (*rows)++;
    }

    fclose(file);
    return grid;
}

bool inbounds(cordinate c, int row_length, int col_length){
    return (c.row >= 0 && c.row < row_length) && (c.col >= 0 && c.col < col_length);
}


bool square_exists(int row_length, int col_length, char **grid, cordinate *top_left, cordinate *top_right){
    int length = top_right->col - top_left->col;
    cordinate bottom_left = {.row = top_left->row+length,top_left->col};
    cordinate bottom_right = {.row = top_right->row+length,top_right->col};
    if(inbounds(bottom_left,row_length,col_length) && inbounds(bottom_right,row_length,col_length)){
        if(grid[bottom_left.row][bottom_left.col] == '#' && grid[bottom_right.row][bottom_right.col] == '#'){
            return true;
        }
    }
    return false;
}

void search_coords(int row_length,int col_length,char **grid,cordinate coords[col_length],int coord_counter){
    for(int i=0;i<coord_counter;i++){
        for(int j = i+1;j<coord_counter;j++){
            int length = coords[j].col - coords[i].col;

            if(square_exists(row_length,col_length,grid, &coords[i], &coords[j])){
                square_count++;
            }
            // printf("Co-ord 1: (%d,%d) , Co-ord 2: (%d,%d). Length betwwen: %d \n",coords[i].row,coords[i].col,coords[j].row,coords[j].col,length);
            // printf("Co-ord bottom left: (%d,%d) , Co-ord bottom right: (%d,%d) \n",coords[i].row+length,coords[i].col,coords[j].row+length,coords[j].col);
        }
    }
}

int main(void){
    int row_length;
    int col_length;

    char **grid = load_grid("day3_input.txt", &row_length, &col_length);

    for(int i=0;i<row_length;i++){
        cordinate coords[col_length];
        int coord_counter = 0;
        for(int j = 0;j<col_length;j++){
            if(grid[i][j] == '#'){
                cordinate c = {.row = i,.col=j};
                coords[coord_counter++] = c;
            }
        }
        search_coords(row_length,col_length,grid,coords,coord_counter);
    }
    // for(int i=0;i<coord_counter;i++){
    //     printf("(%d,%d)\n",coords[i].row,coords[i].col);
    // }
    printf("Square count: %d \n",square_count);

    for (int i = 0; i < row_length; i++){
        free(grid[i]);
    }

        free(grid);

        return 0;
}
