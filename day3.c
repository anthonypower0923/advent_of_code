#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>


int square_count = 0;

typedef struct vector{
    int x;
    int y;
} vector;

typedef struct coridinate{
    int row;
    int col;
} cordinate;

typedef struct square {
    cordinate points[4];
} square;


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

int compare_coordinates(const void *a, const void *b) {
    const cordinate *p1 = a;
    const cordinate *p2 = b;

    if (p1->row != p2->row)
        return p1->row - p2->row;

    return p1->col - p2->col;
}

void sort_square(square *s) {
    qsort(s->points, 4, sizeof(cordinate), compare_coordinates);
}

bool is_candidate_square_duplicate(square candidate, square *squares, int square_count){
    for(int i=0;i<square_count;i++){
        square s = squares[i];
        if (memcmp(candidate.points, squares[i].points,sizeof(candidate.points)) == 0) {
                return true;
        }
    }
    return false;
}

void print_coordinate(cordinate *c, char *name){
    printf("Co-ordinate %s: (%d,%d).\n",name,c->col,c->row);
}

void print_vector(vector *v, char *name){
    printf("Vector %s: x:%d , y:%d \n",name,v->x,v->y);
}

int main(void){
    int row_length;
    int col_length;

    char **grid = load_grid("day3_input.txt", &row_length, &col_length);

    cordinate coords[row_length * col_length];
    int coord_counter = 0;


    for(int i=0;i<row_length;i++){
        for(int j = 0;j<col_length;j++){
            if(grid[i][j] == '#'){
                cordinate c = {.row = i,.col=j};
                coords[coord_counter++] = c;
            }
        }
    }

    square *squares = malloc(coord_counter * sizeof(square));

    for(int i=0;i<coord_counter;i++){
        for(int j = i+1;j<coord_counter;j++){
            cordinate point1 = coords[i];
            cordinate point2 = coords[j];
            // print_coordinate(&point1, "point1");
            // print_coordinate(&point2, "point2");
            // Create Vector with two points
            vector v = {.x = point2.col - point1.col , .y = point2.row - point1.row};
            // print_vector(&v, "original");
            // Rotate vector 90 degrees clockwise.
            // To rotate a vector 90 degrees clockwise, you swap its x and y values and negate the original y.
            vector rotated_clockwise;
            rotated_clockwise.x = -v.y;
            rotated_clockwise.y =  v.x;
            // print_vector(&rotated_clockwise, "clockwise");
            // To apply a vector to a coordinate point, simply add the vector's x and y values to the point's col and row
            cordinate clockwise_point3 = {.col = point1.col + rotated_clockwise.x, .row = point1.row + rotated_clockwise.y};
            cordinate clockwise_point4 = {.col = point2.col + rotated_clockwise.x, .row = point2.row + rotated_clockwise.y};
            // print_coordinate(&clockwise_point3, "clockwise point3");
            // print_coordinate(&clockwise_point4, "clockwise_point4");
            if(inbounds(clockwise_point3,row_length,col_length) && inbounds(clockwise_point4,row_length,col_length)){
                if(grid[clockwise_point3.row][clockwise_point3.col] == '#' && grid[clockwise_point4.row][clockwise_point4.col] == '#'){
                    square candidate = {
                        .points = {
                            point1,
                            point2,
                            clockwise_point3,
                            clockwise_point4
                        }
                    };
                    // Check if duplicate square.
                    sort_square(&candidate);
                    if(!is_candidate_square_duplicate(candidate,squares,square_count)){
                        // printf("Found square\n");
                        squares[square_count] = candidate;
                        square_count++;
                    }
                }
            }

            // Rotate vector 90 degrees anti-clockwise.
            // To rotate a vector 90 degrees anti-clockwise, you swap its x and y values and negate the original x
            vector rotated_anti_clockwise;
            rotated_anti_clockwise.x = v.y;
            rotated_anti_clockwise.y = -v.x;
            // print_vector(&rotated_anti_clockwise, "anti-clockwise");
            cordinate anti_clockwise_point3 = {.col = point1.col + rotated_anti_clockwise.x, .row = point1.row + rotated_anti_clockwise.y};
            cordinate anti_clockwise_point4 = {.col = point2.col + rotated_anti_clockwise.x, .row = point2.row + rotated_anti_clockwise.y};
            // print_coordinate(&anti_clockwise_point3, "anti-clockwise point3");
            // print_coordinate(&anti_clockwise_point4, "anti-clockwise_point4");
            if(inbounds(anti_clockwise_point3,row_length,col_length) && inbounds(anti_clockwise_point4,row_length,col_length)){
                if(grid[anti_clockwise_point3.row][anti_clockwise_point3.col] == '#' && grid[anti_clockwise_point4.row][anti_clockwise_point4.col] == '#'){
                    square candidate = {
                        .points = {
                            point1,
                            point2,
                            anti_clockwise_point3,
                            anti_clockwise_point4
                        }
                    };
                    // Check if duplicate square.
                    sort_square(&candidate);
                    if(!is_candidate_square_duplicate(candidate,squares,square_count)){
                        // printf("Found square\n");
                        squares[square_count] = candidate;
                        square_count++;
                    }
                }
            }


        }
    }
    printf("Square count: %d \n",square_count);

    for (int i = 0; i < row_length; i++){
        free(grid[i]);
    }

        free(grid);

        return 0;
}
