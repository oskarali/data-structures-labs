// 2025 Oskar Ali

#include "queue.h"


struct minheap {
    struct task *tasks[100]; 
    int size;                       
};

// creates an empty min binary heap
struct minheap *create_heap() {
    struct minheap *h = malloc(sizeof(*h));
    if (!h) {
        printf("failed!\n");
        exit(1);
    }
    h->size = 0;
    return h;
}

// inserts element in the heap
int insert_heap(struct minheap *h, struct task *t) {
    if (h->size >= 100) {   // if the heap is full
        return 0;
    }

    // inserts it at the end
    int index = h->size;
    h->tasks[index] = t;
    h->size++;

    
    int parent = (index - 1) / 2;
    while (index > 0 && (h->tasks[index]->pages < h->tasks[parent]->pages || (h->tasks[index]->pages == h->tasks[parent]->pages && h->tasks[index]->time_stamp < h->tasks[parent]->time_stamp))) {
        
        // swaps the elements
        struct task *temp = h->tasks[index];
        h->tasks[index] = h->tasks[parent];
        h->tasks[parent] = temp;

        index = parent;
        parent = (index - 1) / 2;
    }

    return 1;
}

// deletes the minimum element from the heap
int delete_heap(struct minheap *h) {
    if (h->size == 0) {
        return 0; // if the heap is empty
    } 

    // Replaces the root with the last element
    h->tasks[0] = h->tasks[h->size - 1];
    h->size--;

    
    int index = 0;
    while (1) {
        int smallest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < h->size && (h->tasks[left]->pages < h->tasks[smallest]->pages || (h->tasks[left]->pages == h->tasks[smallest]->pages && h->tasks[left]->time_stamp < h->tasks[smallest]->time_stamp))) {
            smallest = left;
        }

        if (right < h->size && (h->tasks[right]->pages < h->tasks[smallest]->pages || (h->tasks[right]->pages == h->tasks[smallest]->pages && h->tasks[right]->time_stamp < h->tasks[smallest]->time_stamp))) {
            smallest = right;
        }

        if (smallest == index) {
            break;
        } 

        //swaps the elements
        struct task *temp = h->tasks[index];
        h->tasks[index] = h->tasks[smallest];
        h->tasks[smallest] = temp;

        index = smallest;
    }

    return 1;
}

// finds the task with the fewest pages
struct task *findmin(struct minheap *h) {
    if (h->size == 0) {
        return NULL;
    } 
    return h->tasks[0];
}

// checks if heap is empty
int is_empty(struct minheap *h) {
    return h->size == 0;
}

// displays the queue
void display_heap(struct minheap *h) {
    printf("Queue: ");
    for (int i = 0; i < h->size; i++) {
        printf("[task: %d pages, arrived at second %d] , ", h->tasks[i]->pages, h->tasks[i]->time_stamp);
    }
    printf("\n");
}

// destroys heap and frees memory
void destroy_heap(struct minheap *h) {
    free(h);
}
