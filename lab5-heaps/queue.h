
#include "task.h"

#ifndef QUEUE_H_
#define QUEUE_H_

#include <stdio.h>
#include <stdlib.h>

//an incomplete declaration for a min binary heap
struct minheap;

//create an empty binary heap
struct minheap *create_heap();

//insert an element
int insert_heap(struct minheap *h, struct task *t);

//delete an element
int delete_heap(struct minheap *h);

//find the minimun value in a heap
struct task *findmin(struct minheap *h);

//destroy a heap and release the space allocated to the heap
void destroy_heap(struct minheap *h);

//prints the heap represented in the array
void display_heap(struct minheap *h);

//check whether the queue is empty
int is_empty(struct minheap *h);


#endif
