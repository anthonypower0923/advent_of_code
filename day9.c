#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define QUEUE_SIZE 30600
#define ALL_LINKS 0b1111

typedef enum visit_status{
    NOT_VISITED = 0,
    VISITED
} visit_status;

typedef enum direction{
    // Mask 0001
    TOP = 1 << 3, // 1000
    BOTTOM = 1 << 2, // 0100
    LEFT = 1 << 1, // 0010
    RIGHT = 1 << 0 // 0001
} direction;

#define PIPE_F (BOTTOM | RIGHT)
#define PIPE_7 (BOTTOM | LEFT)
#define PIPE_L (TOP | RIGHT)
#define PIPE_J (TOP | LEFT)
#define PIPE_OBS 0b0000
#define PIPE_DAM 0b1111
#define PIPE_HORI (LEFT | RIGHT)
#define PIPE_VERT (TOP | BOTTOM)

typedef struct grid_position{
    int row;
    int col;
    direction directional_link_to_caller; // Inverse direction of caller to callee
} grid_position;

typedef struct queue{
    grid_position data[QUEUE_SIZE];
    size_t head;
    size_t tail;
    size_t size;
} queue;

typedef struct stack{
    grid_position data[QUEUE_SIZE];
    size_t top;
    size_t size;
} stack;

void enqueue(queue *queue,grid_position position){
    if(queue->size == QUEUE_SIZE){
        return;
    }
    queue->data[queue->tail] = position;
    queue->tail = (queue->tail+1) % QUEUE_SIZE;
    queue->size++;
    return;
}

bool dequeue(queue *queue,grid_position *position){
    if(queue->size == 0){
        return false;
    }
    *position = queue->data[queue->head];
    queue->head = (queue->head+1) % QUEUE_SIZE;
    queue->size--;
    return true;
}

void push(stack *stack,grid_position position){
    if(stack->size == QUEUE_SIZE){
        return;
    }
    stack->data[stack->top] = position;
    stack->top++;
    stack->size++;
}

bool pop(stack *stack,grid_position *position){
    if(stack->size == 0){
        return false;
    }
    stack->top--;
    *position = stack->data[stack->top];
    stack->size--;
    return true;
}

char **load_grid(char *filename, size_t *rows, size_t *cols) {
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

char map_pipe_to_character(uint8_t pipe) {
    switch (pipe) {
        case PIPE_OBS:
            return '#';

        case PIPE_DAM:
            return '.';

        case PIPE_VERT:
            return '|';

        case PIPE_HORI:
            return '-';

        case PIPE_F:
            return 'F';

        case PIPE_7:
            return '7';

        case PIPE_L:
            return 'L';

        case PIPE_J:
            return 'J';

        default:
            return '?'; // Invalid pipe
    }
}

int map_pipe_to_print_time(char pipe){
    switch(pipe){
        case '|':
            return 2;
        case '-':
            return 3;
        case 'F':
            return 5;
        case '7':
            return 7;
        case 'L':
            return 11;
        case 'J':
            return 13;
        default:
            return 0;
    }
}

uint64_t calculate_print_time(char **grid,int row_length, int col_length){
    uint64_t total_cost = 0;
    for(int row=0;row<row_length;row++){
        for(int col =0;col<col_length;col++){
            uint64_t row_pos_factor = row;
            uint64_t col_pos_factor = 1000 * col;
            //it goes up by 1 for each tile between this tile and the top edge of the board,
            // and it goes up by 1000 for each tile between this tile and the left edge of the board.
            uint64_t position_factor = 1 + (row_pos_factor + col_pos_factor);
            int pipe_cost = map_pipe_to_print_time(grid[row][col]);
            total_cost+= position_factor * pipe_cost;
        }
    }
    return total_cost;
}

void print_grid(char **grid, int row_length, int col_length){
    for(int i=0;i<row_length;i++){
        for(int j=0;j<col_length;j++){
            printf("%c  ",grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
    return;
}

bool inbounds(int row, int col, int row_length, int col_length){
    return (row >= 0 && row < row_length) && (col >= 0 && col < col_length);
}

uint8_t determine_pipe_connections(uint8_t fixed_links,
                                   uint8_t damaged_links) {

    const uint8_t candidates[] = {
        PIPE_VERT,
        PIPE_HORI,
        PIPE_F,
        PIPE_7,
        PIPE_L,
        PIPE_J
    };

    uint8_t selected = 0;
    int valid_candidates = 0;

    for (size_t i = 0; i < sizeof(candidates) / sizeof(candidates[0]); i++) {

        uint8_t candidate = candidates[i];

        // Candidate must contain all confirmed connections.
        if ((candidate & fixed_links) != fixed_links) {
            continue;
        }

        // Candidate cannot connect in a direction without a neighbour.
        if ((candidate & ~(fixed_links | damaged_links)) != 0) {
            continue;
        }

        selected = candidate;
        valid_candidates++;
    }

    // Only return a result if exactly one candidate is valid.
    if (valid_candidates == 1) {
        return selected;
    }

    return 0;
}

void calculate_viable_pipes(int valid_directions,direction possible_directions[valid_directions],direction parent_direction, uint8_t pipes[],size_t *num_pipes){
    for(int i=0;i<valid_directions;i++){
        uint8_t potential = possible_directions[i] | parent_direction;
        switch (potential) {
            case PIPE_VERT:{
                pipes[(*num_pipes)++] = PIPE_VERT;
                break;
            }
            case PIPE_HORI:{
                pipes[(*num_pipes)++] = PIPE_HORI;
                break;
            }
            case PIPE_F:{
                pipes[(*num_pipes)++] = PIPE_F;
                break;
            }
            case PIPE_7:{
                pipes[(*num_pipes)++] = PIPE_7;
                break;
            }
            case PIPE_L:{
                pipes[(*num_pipes)++] = PIPE_L;
                break;
            }
            case PIPE_J:{
                pipes[(*num_pipes)++] = PIPE_J;
                break;
            }
            default:
                break;
        }
    }
}

direction get_other_direction(uint8_t pipe, direction parent_direction) {
    return pipe ^ parent_direction;
}

bool pipe_has_direction(uint8_t pipe,direction direction){
    return (pipe & direction) != 0;
}

const char *direction_to_string(direction dir) {
    switch (dir) {
        case TOP: return "TOP";
        case BOTTOM: return "BOTTOM";
        case LEFT: return "LEFT";
        case RIGHT: return "RIGHT";
        default: return "UNKNOWN";
    }
}

void print_current_position(grid_position pos, uint8_t links, visit_status status) {
    printf("Position: [%d][%d]\n", pos.row, pos.col);
    printf("Pipe: %c\n", map_pipe_to_character(links));
    printf("Direction to caller: %s\n", direction_to_string(pos.directional_link_to_caller));
    printf("Visit status: %s\n", status == VISITED ? "VISITED" : "NOT_VISITED");
}

void get_pipe_directions(uint8_t pipe, direction directions[2],int *count) {
    if (pipe_has_direction(pipe, TOP)) {
        directions[(*count)++] = TOP;
    }

    if (pipe_has_direction(pipe, BOTTOM)) {
        directions[(*count)++] = BOTTOM;
    }

    if (pipe_has_direction(pipe, LEFT)) {
        directions[(*count)++] = LEFT;
    }

    if (pipe_has_direction(pipe, RIGHT)) {
        directions[(*count)++] = RIGHT;
    }

    return;
}

bool create_pipe_chain(char **grid,size_t row_length,size_t col_length,uint8_t (*grid_position_links)[2], size_t total_visitable_positions_count, grid_position pos, size_t visited_count){
    bool is_start = (pos.row == 0 && pos.col == 0);
    size_t index = pos.row * col_length + pos.col;
    // print_current_position(pos,grid_position_links[index][0], grid_position_links[index][1]);
    // Check if visited > If visited and starting position and all nodes are visited
    if(grid_position_links[index][1] == VISITED){
        if(is_start && (visited_count == total_visitable_positions_count)
            && pipe_has_direction(grid_position_links[index][0],pos.directional_link_to_caller)){
                printf("Found viable loop\n");
                return true;
    }
        return false;
    }
    // Mark visited if not visited
    grid_position_links[index][1] = VISITED;
    // printf("Mark as visited\n");
    visited_count++;
    uint8_t viable_pipes[6];
    size_t viable_pipes_count = 0;
    // Does it already have pipe > Does it have pipe
    if(grid[pos.row][pos.col] != '.' && grid[pos.row][pos.col] != '#'){
        // printf("Assigned pipe\n");
        uint8_t current_pipe = grid_position_links[index][0];
        viable_pipes[viable_pipes_count] = current_pipe;
        viable_pipes_count++;
    } else {
        // printf("No assigned pipe\n");
        // If it doesn't have a pipe. Generate list of all possible pipes
        int valid_directions = 0;
        direction directions[4];
        if(pos.directional_link_to_caller != TOP && inbounds(pos.row-1, pos.col,row_length,col_length)){
            uint8_t pipe = grid_position_links[(pos.row-1) * col_length + pos.col][0];
            if(pipe_has_direction(pipe,BOTTOM)){
                directions[valid_directions] = TOP;
                valid_directions++;
            }
        }
        if(pos.directional_link_to_caller != BOTTOM && inbounds(pos.row+1, pos.col,row_length,col_length)){
            uint8_t pipe = grid_position_links[(pos.row+1) * col_length + pos.col][0];
            if(pipe_has_direction(pipe,TOP)){
                directions[valid_directions] = BOTTOM;
                valid_directions++;
            }
        }
        if(pos.directional_link_to_caller != LEFT && inbounds(pos.row, pos.col-1,row_length,col_length)){
            uint8_t pipe = grid_position_links[pos.row * col_length + (pos.col-1)][0];
            if(pipe_has_direction(pipe,RIGHT)){
                directions[valid_directions] = LEFT;
                valid_directions++;
            }
        }
        if(pos.directional_link_to_caller != RIGHT && inbounds(pos.row, pos.col+1,row_length,col_length)){
            uint8_t pipe = grid_position_links[pos.row * col_length + (pos.col+1)][0];
            if(pipe_has_direction(pipe,LEFT)){
                directions[valid_directions] = RIGHT;
                valid_directions++;
            }
        }
        calculate_viable_pipes(valid_directions,directions,pos.directional_link_to_caller,viable_pipes,&viable_pipes_count);
        // For each pipe get other direction and push grid pos in said direction to stack.
    }
    uint8_t original_pipe = grid_position_links[index][0];

    char original_pipe_char = grid[pos.row][pos.col];

    for(int i=0;i<viable_pipes_count;i++){
        grid_position new_pos = pos;
        uint8_t current_pipe = viable_pipes[i];
        // printf("Trying current pipe: %c\n",map_pipe_to_character(current_pipe));
        // Get other direction. Push the grid pos in that direction to stack
        grid_position_links[index][0] = current_pipe;
        grid[pos.row][pos.col] = map_pipe_to_character(current_pipe);
        direction other_direction = get_other_direction(current_pipe,pos.directional_link_to_caller);
        switch (other_direction){
            case TOP:{
                new_pos.row = pos.row-1;
                new_pos.directional_link_to_caller=BOTTOM;
                break;
                }
            case LEFT:{
                new_pos.col=pos.col-1;
                new_pos.directional_link_to_caller=RIGHT;
                break;
                }
            case RIGHT:{
                new_pos.col=pos.col+1;
                new_pos.directional_link_to_caller=LEFT;
                break;
                }
            case BOTTOM:{
                new_pos.row = pos.row+1;
                new_pos.directional_link_to_caller=TOP;
                break;
                }
        }
        // printf("Current position: [%d][%d]\n", pos.row, pos.col);
        // printf("Next position: [%d][%d]\n", new_pos.row, new_pos.col);
        // printf("Travel direction: %s\n", direction_to_string(other_direction));
        // printf("Direction to caller: %s\n",
                // direction_to_string(new_pos.directional_link_to_caller));
        if(create_pipe_chain(grid,row_length,col_length,grid_position_links,total_visitable_positions_count,new_pos,visited_count)) {
            return true;
        }
        // printf("Direction not viable. Reset and try again.\n");
        grid[pos.row][pos.col] = original_pipe_char;
        grid_position_links[index][0] = original_pipe;
    }
    // Mark as unvisited
    grid_position_links[index][1] = NOT_VISITED;

    return false;
}

bool start_pipe_chain(char **grid,size_t row_length,size_t col_length,uint8_t (*grid_position_links)[2],size_t total_visitable_positions_count) {
    // Starting position is always F.
    grid[0][0] = 'F';
    grid_position_links[0][0] = PIPE_F;
    grid_position_links[0][1] = VISITED;

    // First try moving RIGHT from the starting position.
    grid_position right_pos = {
        .row = 0,
        .col = 1,
        .directional_link_to_caller = LEFT
    };

    if (create_pipe_chain(
        grid, row_length, col_length,
        grid_position_links,
        total_visitable_positions_count,
        right_pos, 1
    )) {
        return true;
    }

    // Reset the starting position before trying BOTTOM.
    grid_position_links[0][1] = VISITED;

    // Try moving BOTTOM from the starting position.
    grid_position bottom_pos = {
        .row = 1,
        .col = 0,
        .directional_link_to_caller = TOP
    };

    if (create_pipe_chain(
        grid, row_length, col_length,
        grid_position_links,
        total_visitable_positions_count,
        bottom_pos, 1
    )) {
        return true;
    }

    grid_position_links[0][1] = NOT_VISITED;
    return false;
}

void solve_grid(char **grid,size_t row_length,size_t col_length,uint8_t (*grid_position_links)[2],size_t *total_visitable_positions_count){
    queue queue = {.head = 0, .tail = 0, .size = 0};
    grid_position top_left = {.row=0,.col=0};
    grid_position top_right = {.row=0,.col=col_length-1};
    grid_position bottom_left = {.row=row_length-1,.col=0};
    grid_position bottom_right = {.row=row_length-1,.col=col_length-1};
    // Setting corner links (Array index = row * max_cols + col)
    grid_position_links[0][0] = RIGHT | BOTTOM;
    grid_position_links[col_length - 1][0] = LEFT | BOTTOM;
    grid_position_links[(row_length - 1) * col_length][0] = TOP | RIGHT;
    grid_position_links[(row_length - 1) * col_length + col_length - 1][0] = LEFT | TOP;

    enqueue(&queue,top_left);
    enqueue(&queue,top_right);
    enqueue(&queue,bottom_left);
    enqueue(&queue,bottom_right);

    for(int row=0;row<row_length;row++){
        for(int col=0;col<col_length;col++){
            size_t index = row * col_length + col;
            if(grid[row][col] == '.'){
                // Top perimeter row = 0
                if(row == 0){
                    grid_position_links[index][0] &= ~TOP;
                }
                if(col == 0){
                    grid_position_links[index][0] &= ~LEFT;
                }
                if(row == row_length-1){
                    grid_position_links[index][0] &= ~BOTTOM;
                }
                if(col == col_length-1){
                    grid_position_links[index][0] &= ~RIGHT;
                }
            } else {
                grid_position pos = {.row= row, .col=col};
                switch (grid[row][col]){
                    case '#':{
                        grid_position_links[index][0] = PIPE_OBS;
                        (*total_visitable_positions_count)--;
                        enqueue(&queue,pos);
                        break;
                    }
                    case '|':{
                        grid_position_links[index][0] = PIPE_VERT;
                        enqueue(&queue,pos);
                        break;
                    }
                    case '-':{
                        grid_position_links[index][0] = PIPE_HORI;
                        enqueue(&queue,pos);
                        break;
                    }
                    case 'F':{
                        grid_position_links[index][0] = PIPE_F;
                        enqueue(&queue,pos);
                        break;
                    }
                    case '7':{
                        grid_position_links[index][0] = PIPE_7;
                        enqueue(&queue,pos);
                        break;
                    }
                    case 'L':{
                        grid_position_links[index][0] = PIPE_L;
                        enqueue(&queue,pos);
                        break;
                    }
                    case 'J':{
                        grid_position_links[index][0] = PIPE_J;
                        enqueue(&queue,pos);
                        break;
                    }
                }
            }
        }
    }
    // printf("Queue size: %zu\n",queue.size);
    while(queue.size > 0){
        grid_position pos;
        if(!dequeue(&queue,&pos)){
            break;
        }
        // printf("Dequeud pos: %d,%d . Character: %c\n",pos.row,pos.col,grid[pos.row][pos.col]);
        int row = pos.row;
        int col = pos.col;
        grid_position cell_above = {.row = row-1,.col=col};
        grid_position cell_below = {.row = row+1,.col=col};
        grid_position cell_left = {.row = row,.col=col-1};
        grid_position cell_right = {.row = row,.col=col+1};
        // If damaged pipe, check all neighbouring cells
        if(grid[row][col] == '.'){
            uint8_t damaged_links = 0;
            uint8_t fixed_links = 0;
            // Check cell above
            if(row > 0){
                size_t above_index = cell_above.row * col_length + cell_above.col;
                if(grid[cell_above.row][cell_above.col] == '.'){
                    damaged_links |= TOP;
                }
                else if(grid_position_links[above_index][0] & BOTTOM){
                    fixed_links |= TOP;
                }
            }
            // Check cell below
            if(row < row_length-1){
                size_t below_index = cell_below.row * col_length + cell_below.col;
                if(grid[cell_below.row][cell_below.col] == '.'){
                    damaged_links |= BOTTOM;
                }
                else if(grid_position_links[below_index][0] & TOP){
                    fixed_links |= BOTTOM;
                }
            }
            // Check cell left
            if(col > 0){
                size_t left_index = cell_left.row * col_length + cell_left.col;
                if(grid[cell_left.row][cell_left.col] == '.'){
                    damaged_links |= LEFT;
                }
                else if(grid_position_links[left_index][0] & RIGHT){
                    fixed_links |= LEFT;
                }
            }
            // Check cell right
            if(col < col_length-1){
                size_t right_index = cell_right.row * col_length + cell_right.col;
                if(grid[cell_right.row][cell_right.col] == '.'){
                    damaged_links |= RIGHT;
                }
                else if(grid_position_links[right_index][0] & LEFT){
                    fixed_links |= RIGHT;
                }
            }
            // printf("Valid links: %d\n",valid_links);
            uint8_t selected_links =
                    determine_pipe_connections(fixed_links, damaged_links);
            size_t index = row * col_length + col;
            switch(selected_links){
                case PIPE_VERT:{
                    grid[row][col] = '|';
                    grid_position_links[index][0] = PIPE_VERT;
                    break;
                }
                case PIPE_HORI:{
                    grid[row][col] = '-';
                    grid_position_links[index][0] = PIPE_HORI;
                    break;
                }
                case PIPE_F:{
                    grid[row][col] = 'F';
                    grid_position_links[index][0] = PIPE_F;
                    break;
                }
                case PIPE_7:{
                    grid[row][col] = '7';
                    grid_position_links[index][0] = PIPE_7;
                    break;
                }
                case PIPE_L:{
                    grid[row][col] = 'L';
                    grid_position_links[index][0] = PIPE_L;
                    break;
                }
                case PIPE_J:{
                    grid[row][col] = 'J';
                    grid_position_links[index][0] = PIPE_J;
                    break;
                }
                default:
                    break;
            }
            // if(pos.row == 5 && pos.col == 1){
            //    printf("Valid links: %d\n",selected_links);
            //    printf("%d\n",grid_position_links[index]);
            //    printf("%d\n",PIPE_HORI);
            // }
        }
        // Check neighbouring cells
        if(grid[row][col] != '.'){
            // Check top
            if(inbounds(cell_above.row,cell_above.col,row_length,col_length) && grid[cell_above.row][cell_above.col] == '.'){
                enqueue(&queue,cell_above);
            }
            // Check bottom
            if(inbounds(cell_below.row,cell_below.col,row_length,col_length) && grid[cell_below.row][cell_below.col] == '.'){
                enqueue(&queue,cell_below);
            }
            // Check left
            if(inbounds(cell_left.row,cell_left.col,row_length,col_length) && grid[cell_left.row][cell_left.col] == '.'){
                enqueue(&queue,cell_left);
            }
            if(inbounds(cell_right.row,cell_right.col,row_length,col_length) && grid[cell_right.row][cell_right.col] == '.'){
                enqueue(&queue,cell_right);
            }
        }
    }
}

void write_grid_to_file(char **grid, size_t row_length, size_t col_length,
                        const char *filename) {

    FILE *file = fopen(filename, "w");

    if (file == NULL) {
        perror("File error");
        return;
    }

    // Column headings
    fprintf(file, "    ");

    for (size_t col = 0; col < col_length; col++) {
        fprintf(file, "%3zu", col);
    }

    fprintf(file, "\n");

    // Grid rows
    for (size_t row = 0; row < row_length; row++) {

        // Row heading
        fprintf(file, "%3zu ", row);

        for (size_t col = 0; col < col_length; col++) {
            fprintf(file, "%3c", grid[row][col]);
        }

        fprintf(file, "\n");
    }

    fclose(file);
}

void free_grid(char **grid, size_t row_length) {
    if (grid == NULL) {
        return;
    }

    for (size_t row = 0; row < row_length; row++) {
        free(grid[row]);
    }

    free(grid);
}

void initial_array_population(uint8_t (*grid_position_links)[2],size_t grid_size){
    for(int i=0;i<grid_size;i++){
        grid_position_links[i][0] = ALL_LINKS;
        grid_position_links[i][1] = NOT_VISITED;
    }
}

int main(void){
    size_t row_length;
    size_t col_length;

    char **grid = load_grid("day9_input.txt", &row_length, &col_length);
    size_t grid_size = row_length * col_length;
    uint8_t (*grid_position_links)[2] = malloc(grid_size * sizeof(uint8_t[2]));
    size_t total_visitable_positions_count = grid_size;
    initial_array_population(grid_position_links,grid_size);
    // direction arr[6] = {RIGHT,BOTTOM};
    // direction parent_direction = TOP;
    // uint8_t pipes[6];
    // int pipes_count = 0;
    // viable_pipes(2,arr, parent_direction,pipes,&pipes_count);
    // for(int i=0;i<pipes_count;i++){
    //     printf("%d\n",pipes[i]);
    // }
    grid_position pos = {.row=0,.col=0,.directional_link_to_caller=TOP};
    size_t visited_count = 0;
    solve_grid(grid,row_length,col_length,grid_position_links,&total_visitable_positions_count);
    start_pipe_chain(grid,row_length,col_length,grid_position_links,total_visitable_positions_count);
    //create_pipe_chain(grid,row_length,col_length,grid_position_links,total_visitable_positions_count,pos,visited_count);

    // print_grid(grid,row_length,col_length);
    // write_grid_to_file(grid,row_length,col_length,"day9_output.txt");
    uint64_t cost = calculate_print_time(grid,row_length,col_length);
    printf("Total Cost: %llu\n",cost);

    free_grid(grid,row_length);
    free(grid_position_links);

    return 0;
}
