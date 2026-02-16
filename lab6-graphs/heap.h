

#ifndef QUEUE_H_ 
#define QUEUE_H_

#include <stdio.h>
#include "graph.h"

//structure to represent a min heap node
struct minHeapNode
{
    //the id of the node in graph
    int graph_node_id;
    //the distance between the node and the starting node
    int dist;
};

//structure to the min binary heap
struct minheap{
	//the array size
    int max_size;

    //the last position of the array
    int cur_size;

    //pointer points to an array
    int *pos;

	//pointer points to an array of pointers to the nodes in min heap
	struct minHeapNode** array;
};

//create a new heap node
struct minHeapNode* new_min_heap_node(int n, int dist);


//create an empty binary heap
struct minheap *create_heap(int m);


//insert an element 
int insert_heap(struct minheap *h, struct minHeapNode *n);


//delete an element from the heap
int delete_heap(struct minheap *h);


//decrease the key value (i.e. the dist value of the node n to the starting node),
void decreaseKey(struct minheap* h, int n, int dist);


//find the minimun value in a heap 
struct minHeapNode *findmin(struct minheap *h);


//destroy a heap and release the space allocated to the heap
void destroy_heap(struct minheap *h);


//prints the heap represented in the array
void display_heap(struct minheap *h);


//check whether the queue is empty
int is_empty(struct minheap *h);


#endif