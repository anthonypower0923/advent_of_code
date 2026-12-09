#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define ADJACENCY_LIST_SIZE 2500
#define QUEUE_SIZE 10000

int node_count = 0;

typedef struct grid_position{
    int row;
    int col;
} grid_position;

typedef struct adjacency_node{
    int list[4];
    int adjacency_count;
    int node_val;
} adjacency_node;

typedef struct queue{
    int data[QUEUE_SIZE][2];
    int head;
    int tail;
    int size;
} queue;

adjacency_node *adjacency_list[ADJACENCY_LIST_SIZE];
int visited[ADJACENCY_LIST_SIZE] = {0}; // Zero means not visited , 1 means visited.
grid_position positions[ADJACENCY_LIST_SIZE];

adjacency_node *create_adjacency_node(int node_index){
    adjacency_node *new_node = malloc(sizeof(adjacency_node));
    new_node->adjacency_count = 0;
    new_node->node_val = node_index;
    return new_node;
}

int expected_degree(int row, int col, int num_rows, int num_cols) {
    if ((row == 0 || row == num_rows - 1) &&
        (col == 0 || col == num_cols - 1)) {
        return 2;
    }

    if (row == 0 || row == num_rows - 1 ||
        col == 0 || col == num_cols - 1) {
        return 3;
    }

    return 4;
}

void print_grid(int num_rows, int num_cols, int grid[num_rows][num_cols]) {
    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < num_cols; j++) {
            // printf("%3d ", grid[i][j]);
            if(grid[i][j] == 1){
                printf("Row: %d , Col: %d \n",i,j);
            }
        }
        // printf("\n");
    }
}

void print_adjacency_node(int node_index,adjacency_node *n){
    if(n == NULL){
        return;
    }
    if (n->adjacency_count < 2 || n->adjacency_count > 4) {
        printf("Invalid degree for node %d: %d\n", node_index, n->adjacency_count);
        return;
    }

    for (int i = 0; i < n->adjacency_count; i++) {
        printf("%d", n->list[i]);

        if (i < n->adjacency_count - 1) {
            printf(", ");
        }
    }
    printf("\n");

}

bool exists(int n,int list[4], int length){
    for(int i=0;i<length;i++){
        if(n == list[i]){
            return true;
        }
    }
    return false;
}

void generate_adjacency_list(char *input){
    char *token = strtok(input, "-");
    int node = atoi(token);
    // check if we already have a node at node index
    if(adjacency_list[node] == NULL){
        // if null create one
        adjacency_node *n = create_adjacency_node(node);
        adjacency_list[node] = n;
        node_count++;
    }
    token = strtok(NULL, ",");
    // store pointer to node
    adjacency_node *n = adjacency_list[node];

    while (token != NULL) {
        int adjacent = atoi(token);
        // check if adjacent node already exists in nodes adjacency list
        if(!exists(adjacent, n->list, n->adjacency_count)){
            n->list[n->adjacency_count] = adjacent;
            n->adjacency_count++;
        }
        // need to now add the reverse link ( adjacent node -> node)
        // create a node for adjacency node
        if(adjacency_list[adjacent] == NULL){
            adjacency_node *n = create_adjacency_node(adjacent);
            adjacency_list[adjacent] = n;
            node_count++;
        }
        adjacency_node *a = adjacency_list[adjacent];
        // check if the node already exists in the adjacency nodes adjancency list
        if(!exists(node, a->list, a->adjacency_count)){
            a->list[a->adjacency_count] = node;
            a->adjacency_count++;
        }
        // move the tokeniser to the next ',' instance
        token = strtok(NULL, ",");
    }
}


void free_adjacency_list(adjacency_node *adjacency_list[ADJACENCY_LIST_SIZE]){
    for(int i=0;i<ADJACENCY_LIST_SIZE;i++){
        // print_adjacency_node(i, adjacency_list[i]);
        if(adjacency_list[i] != NULL){
            free(adjacency_list[i]);
        }
    }
}

adjacency_node *get_corner_node(){
    for(int i=0;i<ADJACENCY_LIST_SIZE;i++){
        if(adjacency_list[i] != NULL && adjacency_list[i]->adjacency_count == 2){
            return adjacency_list[i];
        }
    }
    return NULL;
}

int find_common_non_visited(adjacency_node *a, adjacency_node *b,int row,int col,int num_rows,int num_cols) {
    if (a == NULL && b == NULL) {
        return -1;
    }
    int required_degree = expected_degree(row, col, num_rows, num_cols);

    if (a == NULL) {
        for (int i = 0; i < b->adjacency_count; i++) {
            int b_adj = b->list[i];
            if (visited[b_adj] != 1 && adjacency_list[b_adj]->adjacency_count == required_degree){
                return b_adj;
            }
        }
        return -1;
    }
    if (b == NULL) {
        for (int i = 0; i < a->adjacency_count; i++) {
            int a_adj = a->list[i];
            if (visited[a_adj] != 1 && adjacency_list[a_adj]->adjacency_count == required_degree) {
                return a_adj;
            }
        }
        return -1;
    }

    for (int i = 0; i < a->adjacency_count; i++) {
        int a_adj = a->list[i];

        for (int j = 0; j < b->adjacency_count; j++) {
            int b_adj = b->list[j];

            // if (a_adj == b_adj) {
            //     printf("Common neighbour: %d, visited: %d\n",
            //            a_adj, visited[a_adj]);
            // }

            if (a_adj == b_adj && visited[a_adj] != 1 && adjacency_list[a_adj]->adjacency_count == required_degree) {
                return a_adj;
            }
        }
    }

    return -1;
}

bool inbounds(int row, int col, int row_length, int col_length){
    return (row >= 0 && row < row_length) && (col >= 0 && col < col_length);
}

void bfs(const int num_rows,const int num_cols,int grid[num_rows][num_cols]){
    queue q;
    q.head = 0;
    q.tail = 0;
    q.size = 0;
    // Starting coord to queue
    q.data[q.tail][0] = 0;
    q.data[q.tail][1] = 0;
    q.tail = (q.tail + 1) % QUEUE_SIZE;
    q.size++;
    while(q.size > 0){
        int row = q.data[q.head][0];
        int col = q.data[q.head][1];
        q.head = (q.head + 1) % QUEUE_SIZE;
        q.size--;
        // Skip if this position has already been populated
        if (grid[row][col] != -1) {
            continue;
        }
        // printf("Pulled row: %d, col: %d\n",row,col);
        int pulled_node;
        // if(pulled_node == -1){
        //     printf("Row: %d , Col: %d\n",row,col);
        //     }
        if(row == 0 && col == 0){
            // printf("This is starting corner\n");
            adjacency_node *a = get_corner_node();
            pulled_node = a->node_val;
        } else {
            // printf("Need to calculate common element\n");
            // Node to the left
            adjacency_node *a = NULL;
            if(inbounds(row,col-1,num_rows,num_cols)){
                int v = grid[row][col-1];
                a = adjacency_list[v];
            }
            // printf("A: %d \n",(a!=NULL) ? a->node_val : -1);
            // Node above it
            adjacency_node *b = NULL;
            if(inbounds(row-1,col,num_rows,num_cols)){
                int v = grid[row-1][col];
                b = adjacency_list[v];
            }

            // Check adjacency lists when reconstruction fails
            // if (pulled_node == 815 || pulled_node == 342) {
            //     printf("Node %d placed at [%d][%d]\n",
            //            pulled_node, row, col);
            // }
            // printf("B: %d \n",(b!=NULL) ? b->node_val : -1);
            // Node that is common to both but not in visited
            pulled_node = find_common_non_visited(a,b,row,col,num_rows,num_cols);
            // if (row == 0) {
            //     printf("Top row node %d has degree %d\n",
            //            pulled_node,
            //            adjacency_list[pulled_node]->adjacency_count);
            // }
        }
        if (pulled_node == -1) {
            printf("No node found at [%d][%d]\n", row, col);
            return;
        }
        // printf("Pulled node: %d\n",pulled_node);
        grid[row][col] = pulled_node;
        visited[pulled_node] = 1;
        grid_position pos = {.row = row, .col = col};
        positions[pulled_node] = pos;
        // printf("Placed %d at [%d][%d]\n", pulled_node, row, col);
        // Add adjacent things to queue
        adjacency_node *adjacent = adjacency_list[pulled_node];
        // Add position to right
        if(inbounds(row,col+1,num_rows,num_cols)){
            q.data[q.tail][0] = row;
            q.data[q.tail][1] = col+1;
            q.tail = (q.tail + 1) % QUEUE_SIZE;
            q.size++;
        }
        // Add position to bottom
        if(inbounds(row+1,col,num_rows,num_cols)){
            q.data[q.tail][0] = row+1;
            q.data[q.tail][1] = col;
            q.tail = (q.tail + 1) % QUEUE_SIZE;
            q.size++;
        }
    }
}

int main(void){
    // adjacency_node *n = create_adjacency_node(9);
    // n->list[0] = 4;
    // adjacency_list[9] = n;
    // char *s = "5-7,6,2";
    FILE *file = fopen("day6_input.txt", "r");

    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    char function_input[256];

    while (fgets(function_input, sizeof(function_input), file) != NULL) {
        generate_adjacency_list(function_input);
    }
    fclose(file);

    // print_adjacency_node(1673, adjacency_list[1673]);
    // printf("\n");
    // print_adjacency_node(1585, adjacency_list[1585]);
    // printf("\n");
    // print_adjacency_node(342, adjacency_list[342]);
    // printf("\n");
    // print_adjacency_node(815, adjacency_list[815]);
    // printf("\n");

    // printf("node count: %d\n",node_count);
    int num_rows = sqrt(node_count);
    int num_cols = sqrt(node_count);
    int grid[num_rows][num_cols];
    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < num_cols; j++) {
            grid[i][j] = -1;
        }
    }
    // printf("%d",adjacency_list[2026]->node_val);
    // const int num_rows,const int num_cols,int grid[num_rows][num_cols]
    bfs(num_rows,num_cols,grid);
    // printf("Initial\n");
    // print_grid(num_rows,num_cols,grid);

    int mid_row = num_rows / 2;
    int mid_col = num_cols / 2;

    int midpoint_node = grid[mid_row][mid_col];

    printf("Midpoint position: [%d][%d]\n", mid_row, mid_col);
    printf("Midpoint node: %d\n", midpoint_node);

    for(int i=1;i<4;i++){
        grid_position pos = positions[i];
        printf("Node: %d  Row: %d, Col: %d\n",i,pos.row,pos.col);
        int x = pos.col;
        int y = (num_rows - 1) - pos.row;
        printf("Node: %d  X:%d, Y:%d\n",i,x,y);
    }
    grid_position pos = positions[2026];
    int x = pos.col;
    int y = (num_rows - 1) - pos.row;
    // Difference between y and desired x value is 60 For node 1:(13+47)
    int new_x = 60 - y;
    // Difference between x and desired y value is 66 For node 1:(36+30)
    int new_y = 66 - x;
    printf("Node: %d  X:%d, Y:%d\n",2026,new_x,new_y);
    free_adjacency_list(adjacency_list);
}
