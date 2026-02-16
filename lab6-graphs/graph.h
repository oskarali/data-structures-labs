
#ifndef GRAPH_H_ 
#define GRAPH_H_


#include <stdio.h>


//declare a structure for adjacent node in a adjacent list
struct adjListNode
{
    //the id of the node in the graph
    int graph_node_id;
    //the weight of the edge from this node to another node.
    int weight;
    //pointer points to the next element in an adjacent list
    struct adjListNode *next;
};

//declear a structure to present an adjacency list 
struct adjList {
    struct adjListNode* head;
};

// declare a structure to represent a graph. 
struct graph {
    int N;
    struct adjList* array;
};


//create a graph
struct graph* createGraph(int);


//display an edge between the source node and the target node
void displayGraph(struct graph*, char **cities);


//add an edge between the source node and the target node
void addEdge(struct graph* graph, int source, int target, int weight);


//delete the edge between the source node and the target node
void deleteEdge(struct graph* graph, int source, int target);

#endif