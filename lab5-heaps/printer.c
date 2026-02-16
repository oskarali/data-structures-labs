//2025 Oskar Ali

#include <stdio.h>
#include <stdlib.h>
#include "printer.h"
#include "task.h"

void tick(struct printer *p) {
    
    if (p->current_task != NULL) {   // if the printer has a task then remove one second from the time remaining
        if (p->time_remaining > 0) {
            p->time_remaining--;
        }
        
        if (p->time_remaining == 0) {  // if task is done then free the task
            free(p->current_task);
            p->current_task = NULL;
        }
    }
}

int is_busy(struct printer *p) {

    return (p->current_task != NULL);
}


void start_next_task(struct printer *p, struct task *t) {          // checks how long the task takes

    p->current_task = t;

    p->time_remaining = (t->pages * 60) / p->page_rate;    

    if (p->time_remaining == 0) {    
        p->time_remaining = 1;
    } 
    
}

void display_printer_status(struct printer *p) {   // displays the current status of the printer

    if (is_busy(p)) {
        printf("--Printer is Busy--\n");
        printf("--%u seconds for the task to be completed.--\n", p->time_remaining);
    } else {
        printf("--Printer is not busy--\n");
    }
}
