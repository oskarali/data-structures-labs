//2025 Oskar Ali

#include <stdio.h>
#include <stdlib.h>
#include "queue.h"
#include "task.h"


struct queue* create_queue() {            // creates a new and empty queue

    struct queue *q = malloc(sizeof(struct queue));

    if (q == NULL) {
        fprintf(stderr, "Failed!\n");    // check if memory allocation failed
        exit(1);
    }

    q->front = NULL;
    q->rear = NULL;

    return q;
}


void enqueue(struct queue *q, struct task *t) {           // function that adds a task to the end of queue

    struct node *new_node = malloc(sizeof(struct node));

    if (new_node == NULL) {
        fprintf(stderr, "Failed!\n");   // check if memory allocation failed
        exit(1);
    }

    new_node->data = t;
    new_node->next = NULL;        // next is set to NULL because it will be the last

    if (q->rear == NULL) {      // if the queue is empty then new node becomes the front and rear
        
        q->front = new_node;
        q->rear = new_node;
    } else {
        q->rear->next = new_node;
        q->rear = new_node;
    }
}


struct task* dequeue(struct queue *q) {     // removes the task in the fron of queue and returns it

    if (q->front == NULL) {
        return NULL;            // if queue empty then return NULL
    }

    struct node *temp = q->front;            // puts first node in temporary pointer
    struct task *dequeue_task = temp->data;  // stores the task
    q->front = q->front->next;        // moves the front to the next node

    if (q->front == NULL) {
        q->rear = NULL;
    }

    free(temp);
    return dequeue_task;
}



void display_queue(struct queue *q) {           // displays all the tasks in the queue

    struct node *temp = q->front;
    printf("QUEUE:\n");

    if (temp == NULL) {        // if empty it stops
        
        return;
    }

    while (temp != NULL) {                            // if not goes throught each node and prints the task
        printf("TASK [%d pages, arrives at second %d ]\n",
               temp->data->pages, temp->data->time_stamp);
        temp = temp->next;
    }
}

int is_empty(struct queue *q) {
    return (q->front == NULL);
}
