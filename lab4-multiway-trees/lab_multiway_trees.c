//2025 Oskar Ali

#include <stdio.h>
#include <stdlib.h>

#include "lab_multiway_trees.h"


#define MAX 4


struct node {
    struct node *children[MAX]; 
    int keys[MAX - 1];          
    int key_count;              
};





// Global pointer
struct node *root = NULL;

// Creates a node with given keys, number of them and pointer to children
struct node *createNode(int keys[], int count, struct node *children[]) 
{
    struct node *newNode = (struct node *)malloc(sizeof(struct node));
    newNode->key_count = count;
    
    for (size_t i = 0; i < count; i++) {
        newNode->keys[i] = keys[i];
        newNode->children[i] = children[i];
    }
    newNode->children[count] = children[count];

    return newNode;
}

// Function to traverse the B-tree using inorder
void traverse(struct node *tree, int level) 
{
    if (tree == NULL) {
        return;
    }
    for (size_t i = 0; i < tree->key_count; i++) {

        traverse(tree->children[i], level + 1);
        printf("\n");
        for (size_t j = 0; j < level; j++) {

            printf("  ");
        }
        printf("%d ", tree->keys[i]);
    }
    traverse(tree->children[tree->key_count], level + 1);
}

// Function to search for a key in the B-tree
struct node *search(struct node *tree, int val) {
    if (tree == NULL) {
        return NULL; // Tree is empty
    }

    int i = 0;
    while (i < tree->key_count && val > tree->keys[i]) {
        i++;
    }

    if (i < tree->key_count && val == tree->keys[i]) {
        return tree; 
    }

    if (tree->children[i] == NULL) { 
        return NULL; 
    }

    return search(tree->children[i], val);
}


