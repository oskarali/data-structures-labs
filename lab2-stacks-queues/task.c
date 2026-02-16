//2025 Oskar Ali

#include <stdio.h>
#include <stdlib.h>
#include "task.h"


struct task* create_task(int ct) {                 // creates a new task with a timestamp

    struct task *t = malloc(sizeof(struct task));    // makes memory for new task

    if (t == NULL) {
        fprintf(stderr, "Failed!\n");  // check if memory allocation failed
        exit(1);
    }

    t->time_stamp = ct;
    t->pages = 0;         // the number of pages will be set in main

    return t;
}
