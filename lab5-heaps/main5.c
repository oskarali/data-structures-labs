#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "printer.h"
#include "queue.h"
#include "task.h"

int main() {
    srand((unsigned)time(NULL));

    struct printer sim_printer;
    sim_printer.page_rate = 60;
    sim_printer.current_task = NULL;
    sim_printer.time_remaining = 0;
    
    //creates priority queue
    struct minheap *heap = create_heap();

    for (int current = 1; current <= 10; current++) {  // simulation is 10 seconds

        int random = 1 + rand() % 3;
        if (random == 3) {  // creates a new task if random is three
            struct task *new_task = create_task(current);
            new_task->pages = 1 + rand() % 10;

            insert_heap(heap, new_task); // Insert task into queue
        }

        printf("Simulation at Second %d\n", current);
        display_printer_status(&sim_printer);
        display_heap(heap); 
        printf("\n");

        if (!is_busy(&sim_printer) && !is_empty(heap)) {
            struct task *next_task = findmin(heap);
            delete_heap(heap);               // remove task from queue
            start_next_task(&sim_printer, next_task);
        }

        tick(&sim_printer);  // remaining time reduces by one
    }

    printf("Simulation Ends\n");

    while (!is_empty(heap)) {  // frees all the remaining tasks
        struct task *leftover = findmin(heap);
        delete_heap(heap);
        free(leftover);
    }
    destroy_heap(heap);  // Frees memory

    return 0;
}
