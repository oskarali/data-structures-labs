//2025 Oskar Ali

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
    
    struct queue *que = create_queue();     //creates the queue
    
    for (int current_sec = 1; current_sec <= 10; current_sec++) {       // a for loop that runs the simulation from 1 to 10 seconds

        
        int random = 1 + rand() % 3;                // generates a random number between 1 and 3
        if (random == 3) {                         // if random is 3 creates a new task with current second
            struct task *new_task = create_task(current_sec);
            
            new_task->pages = 1 + rand() % 5;

            enqueue(que, new_task);     // adds new task into queue
        }

        
        
        
        printf("Simulation at Second %d\n", current_sec);        //displays the status
        display_printer_status(&sim_printer);
        display_queue(que);                                           
        printf("\n");  


        if (current_sec > 1 && !is_busy(&sim_printer) && !is_empty(que)) {
            
            struct task *next_task = dequeue(que);
            start_next_task(&sim_printer, next_task);
        }


        tick(&sim_printer);    //reduces remaining time by 1 sec

    }

    printf("SIMULATION ENDS\n");

    
    while (!is_empty(que)) {                    // checks if queue is not empty and frees remaining tasks
        struct task *leftover = dequeue(que);
        free(leftover);
    }
    free(que);               // all memory is freed

    return 0;
}
