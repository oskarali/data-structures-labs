//2025 Oskar Ali

#include <stdio.h>
#include <stdlib.h>
#include "heap.h"


struct minHeapNode* new_min_heap_node(int n, int dist) {  //creates a new min heap node

    struct minHeapNode* node = malloc(sizeof *node);
    node->graph_node_id = n;
    node->dist = dist;

    return node;
}


struct minheap* create_heap(int m) {  //creates a new heap with a given node

    struct minheap* heap = malloc(sizeof *heap);
    heap->max_size = m;
    heap->cur_size = 0;
    heap->pos = malloc(m * sizeof *heap->pos);
    heap->array = malloc(m * sizeof *heap->array);

    return heap;
}


int insert_heap(struct minheap* h, struct minHeapNode* n) { //insert node into heap

    if (h->cur_size == h->max_size) {
        return 0;
    } 

    int i = h->cur_size++;
    h->array[i] = n;

    
    while (i > 0 && h->array[i]->dist < h->array[(i - 1) / 2]->dist) {    // bubbles it up
        struct minHeapNode* temp = h->array[i];
        h->array[i] = h->array[(i - 1) / 2];
        h->array[(i - 1) / 2] = temp;
        i = (i - 1) / 2;
    }

    return 1;
}


int delete_heap(struct minheap* h) {  //deletes minimum element from heap
    if (h->cur_size == 0) {
        return 0;
    }

    h->array[0] = h->array[--h->cur_size];

    
    int i = 0;
    while (1) {         //bubbles it down
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;

        if (left < h->cur_size && h->array[left]->dist < h->array[smallest]->dist)
            smallest = left;
            
        if (right < h->cur_size && h->array[right]->dist < h->array[smallest]->dist)
            smallest = right;

        if (smallest == i) {
            break;
        }

        struct minHeapNode* temp = h->array[i];
        h->array[i] = h->array[smallest];
        h->array[smallest] = temp;
        i = smallest;
    }

    return 1;
}


void decreaseKey(struct minheap* h, int n, int dist) {  //decrease distance from a node
    
    for (int i = 0; i < h->cur_size; i++) {

        if (h->array[i]->graph_node_id == n) {
            h->array[i]->dist = dist;

            
            while (i > 0 && h->array[i]->dist < h->array[(i - 1) / 2]->dist) {  //bubbles it up
                
                struct minHeapNode* temp = h->array[i];
                h->array[i] = h->array[(i - 1) / 2];
                h->array[(i - 1) / 2] = temp;
                i = (i - 1) / 2;
            }

            break;
        }
    }
}


struct minHeapNode* findmin(struct minheap* h) {    //finds minimum element in heap
    if (h->cur_size == 0) {

        return NULL;
    } 

    return h->array[0];    
}


void destroy_heap(struct minheap* h) {  //frees the heap

    free(h->pos);
    free(h->array);
    free(h);
}


int is_empty(struct minheap* h) {  //checks if heap is empty
    
    return h->cur_size == 0;
}


void display_heap(struct minheap* h) {  //displays the heap
    
    printf("Min Heap: ");

    for (int i = 0; i < h->cur_size; i++) {
        printf("[Node: %d, Dist: %d] ", h->array[i]->graph_node_id, h->array[i]->dist);
    }

    printf("\n");
}
