//2025 Oskar Ali

#include <stdio.h>
#include <stdlib.h>
#include "graph.h"


struct graph* createGraph(int n) {   //creates graph with n nodes
    
    struct graph* g = malloc(sizeof *g);

    if (!g) {
        printf("failed!\n");
        exit(1);
    }

    g->N = n;
    g->array = malloc(n * sizeof *g->array);

    if (!g->array) {
        printf("failed!\n");
        exit(1);
    }
    
    for (int i = 0; i < n; i++) {
        g->array[i].head = NULL;
    }
    
    return g;
}


void addEdge(struct graph* graph, int source, int target, int weight) {  //addds edge between source and target
    
    struct adjListNode* newNode = malloc(sizeof *newNode);

    if (!newNode) {
        printf("failed!\n");
        exit(1);
    }

    newNode->graph_node_id = target;
    newNode->weight = weight;
    newNode->next = graph->array[source].head;
    graph->array[source].head = newNode;
}



void deleteEdge(struct graph* graph, int source, int target) {  //deletes edge from source to target
    
    struct adjListNode* current = graph->array[source].head;
    struct adjListNode* prev = NULL;
    
    while (current != NULL && current->graph_node_id != target) {
        prev = current;
        current = current->next;
    }
    
    if (current == NULL) {   // if current = NULL edge not found
        return;
    }  

    if (prev == NULL) {
        graph->array[source].head = current->next;

    } else {
        prev->next = current->next;
    }
    
    free(current);
}


void displayGraph(struct graph* g, char **cities) {  //displays adjacency list of graph
    
    for (int i = 0; i < g->N; i++) {
        struct adjListNode* temp = g->array[i].head;

        printf("%s:", cities[i]);

        while (temp) {
            printf(" -> %s (%d)", cities[temp->graph_node_id], temp->weight);
            temp = temp->next;
        }

        printf("\n");
    }
}
