//2025 Oskar Ali

#include <stdio.h>
#include <stdlib.h>

#include "lab_multiway_trees.h"

int main() 
{
    // Max amount of children for all nodes is 4
    struct node *leaf_children[4] = {NULL, NULL, NULL, NULL};

    // Create the left sub-tree
    int leaf1_keys[2] = {18, 27};
    struct node *leaf1 = createNode(leaf1_keys, 2, leaf_children);

    int leaf2_keys[2] = {30, 31};
    struct node *leaf2 = createNode(leaf2_keys, 2, leaf_children);

    int leaf3_keys[2] = {36, 39};
    struct node *leaf3 = createNode(leaf3_keys, 2, leaf_children);

    int inter1_keys[2] = {29, 32};
    struct node *inter1_children[3] = {leaf1, leaf2, leaf3};
    struct node *inter1 = createNode(inter1_keys, 2, inter1_children);

    // Create the right sub-tree
    int leaf4_keys[2] = {46, 47};
    struct node *leaf4 = createNode(leaf4_keys, 2, leaf_children);

    int leaf5_keys[3] = {54, 59, 61};
    struct node *leaf5 = createNode(leaf5_keys, 3, leaf_children);

    int leaf6_keys[2] = {67, 72};
    struct node *leaf6 = createNode(leaf6_keys, 2, leaf_children);

    int inter2_keys[2] = {49, 63};
    struct node *inter2_children[3] = {leaf4, leaf5, leaf6};
    struct node *inter2 = createNode(inter2_keys, 2, inter2_children);


    // Create the root
    int root_keys[1] = {45};
    struct node *root_children[2] = {inter1, inter2};
    struct node *root = createNode(root_keys, 1, root_children);

    if (root == NULL) {
        printf("Error\n");
        return 1;
    }

    // Display the B-tree
    printf("\nThe created B-tree:\n");
    traverse(root, 0);
    printf("\n");

    // Menu for searching
    int option, key;
    while (1) {
        printf("\n1. Search\n2. Quit\n");
        printf("Enter your option: ");

        if (scanf("%d", &option) != 1) {  
            printf("Invalid option\n");
            while (getchar() != '\n');  
            continue;
        }

        if (option == 1) {
            printf("Enter the value to search for: ");

            if (scanf("%d", &key) != 1) {
                printf("Invalid option\n");
                while (getchar() != '\n');  
                continue;
            }

            struct node *result = search(root, key);
            if (result != NULL) {
                printf("The key %d is found\n", key);
            } else {
                printf("The key %d is NOT found\n", key);
            }
        } else if (option == 2) {
            break;  // Exit the loop
        } else {
            printf("Invalid option\n");
        }
    }

    return 0;
}
