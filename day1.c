#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

typedef enum heap_type {
    MAX_HEAP,
    MIN_HEAP
} heap_type;

typedef struct heap_node{
    int value;
    int freq;
} heap_node;

typedef struct heap_s{
    size_t size;
    size_t capacity;
    heap_node **heap_array;
    heap_type type;
} heap_s;

heap_s *create_heap(size_t capacity, heap_type type){
    heap_s *heap = malloc(sizeof(heap_s));
    if(heap == NULL){
        return NULL;
    }
    heap->heap_array = malloc(capacity * sizeof(heap_node *));
    heap->capacity = capacity;
    heap->size = 0;
    heap->type = type;
    return heap;
}

bool has_higher_priority(heap_s *heap, heap_node *nodeA, heap_node *nodeB){
    if(heap->type == MAX_HEAP){
        return nodeA->freq > nodeB->freq;
    }
    return nodeA->freq < nodeB->freq;
}

heap_node *create_heap_node(int value){
    heap_node *node = malloc(sizeof(heap_node));
    node->value = value;
    node->freq = 1;
    return node;
}

void heap_bubble_up(heap_s *heap,size_t index){
    while(index > 0){
        size_t parent_index = (index-1) / 2;
        heap_node *curr = heap->heap_array[index];
        heap_node *parent = heap->heap_array[parent_index];
        if(!has_higher_priority(heap, curr, parent)){
            break;
        }
        else {
            heap_node *temp = heap->heap_array[index];
            heap->heap_array[index] = heap->heap_array[parent_index];
            heap->heap_array[parent_index] = temp;
        }
        index = parent_index;
    }
    return;
}

void heap_bubble_down(heap_s *heap, size_t index){
    while(index < heap->size){
        size_t left_child_index = (index * 2) + 1;
        size_t right_child_index = (index * 2) + 2;
        size_t best = index;

        if(left_child_index < heap->size && has_higher_priority(heap, heap->heap_array[left_child_index], heap->heap_array[best])){
            best = left_child_index;
        }
        if(right_child_index < heap->size && has_higher_priority(heap, heap->heap_array[right_child_index], heap->heap_array[best])){
            best = right_child_index;
        }
        if(best == index){
            break;
        }
        heap_node *temp = heap->heap_array[index];
        heap->heap_array[index] = heap->heap_array[best];
        heap->heap_array[best] = temp;
        index = best;
    }
}

heap_node *extract_node(heap_s *heap){
    if(heap == NULL || heap->size == 0){
            return NULL;
    }
    heap_node *max = heap->heap_array[0];
    heap->size--;
    if(heap->size > 0){
        heap->heap_array[0] = heap->heap_array[heap->size];
        heap_bubble_down(heap,0);
    }
    return max;
}

size_t heap_search(heap_s *heap, int value){
    for(int i=0;i<heap->size;i++){
        heap_node *curr = heap->heap_array[i];
        if(curr != NULL){
            if(curr->value == value){
                return i;
            }
        }
    }
    return -1;
}

void heap_insert(heap_s *heap,int value){
    size_t index = heap_search(heap,value);
    if(index != -1){
        heap->heap_array[index]->freq++;
        if(heap->type == MAX_HEAP){
            heap_bubble_up(heap,index);
        }
        else{
            heap_bubble_down(heap,index);
        }
        return;
    }
    if(heap->size == heap->capacity){
        return;
    }
    heap_node *new_node = create_heap_node(value);
    heap->heap_array[heap->size] = new_node;
    heap->size++;
    heap_bubble_up(heap,heap->size-1);
}

void heap_destroy(heap_s *heap){
    for(int i = 0;i<heap->size;i++){
        if(heap->heap_array[i] != NULL){
            free(heap->heap_array[i]);
        }
    }
    free(heap->heap_array);
    free(heap);
    return;
}

int main(void){
    FILE *file = fopen("input.txt", "r");

    if(file == NULL){
        perror("Error opening file");
        return 1;
    }

    int value;
    size_t count = 0;

    // First pass: count integers
    while(fscanf(file, "%d", &value) == 1){
        count++;
    }
    // Create both heaps
    heap_s *max_heap = create_heap(count, MAX_HEAP);
    heap_s *min_heap = create_heap(count, MIN_HEAP);

    if(max_heap == NULL || min_heap == NULL){
        fclose(file);
        heap_destroy(max_heap);
        heap_destroy(min_heap);
        return 1;
    }
    rewind(file);

    // Second pass: insert integers
    while(fscanf(file, "%d", &value) == 1){
        heap_insert(max_heap, value);
        heap_insert(min_heap,value);
    }

    fclose(file);

    size_t max_total = 0;
    for(int i =0; i<3;i++){
        heap_node *node = extract_node(max_heap);
        printf("Max Node, Val: %d , Freq: %d \n",node->value,node->freq);
        max_total = (max_total == 0) ? node->value : max_total * node->value;
        free(node);
    }
    printf("Max total: %ld \n",max_total);

    size_t min_total = 0;
    for(int i =0; i<3;i++){
        heap_node *node = extract_node(min_heap);
        printf("Min Node, Val: %d , Freq: %d \n",node->value,node->freq);
        min_total = (min_total == 0) ? node->value : min_total * node->value;
        free(node);
    }
    printf("Min total: %ld \n",min_total);

    heap_destroy(max_heap);
    heap_destroy(min_heap);

    return 0;
}
