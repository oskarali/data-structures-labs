//2025 Oskar Ali

#include <stdio.h>
#include <stdlib.h>
#include "lab_binary_trees.h"


struct node {
    int data;
    int balance;
    struct node *left;
    struct node *right;
};


struct node *search(struct node *ptr, int data) {   //searches for node in the avl tree
    if (ptr != NULL) {

        if (data < ptr->data)
            ptr = search(ptr->left, data);

        else if (data > ptr->data)
            ptr = search(ptr->right, data);
    }
    return ptr;
}


struct node *findLargestElement(struct node *tree) {    // finds largest element in the avl tree
    if (tree == NULL)
        return NULL;

    while (tree->right != NULL)
        tree = tree->right;

    return tree;
}


struct node *insert(int data, struct node *tree, bool *ht_inc) {
    
    struct node *aptr, *bptr;

    if (tree == NULL) {
        tree = (struct node *)malloc(sizeof(struct node));
        tree->data = data;
        tree->left = NULL;
        tree->right = NULL;
        tree->balance = 0;
        *ht_inc = TRUE; //  new node is added.
        return tree;
    }

    // Insert into the left sub-tree.
    if (data < tree->data) {
        tree->left = insert(data, tree->left, ht_inc);
        if (*ht_inc) { 
            switch (tree->balance) {
                case -1: 
                    tree->balance = 0;
                    *ht_inc = FALSE;
                    break;

                case 0: 
                    tree->balance = 1;
                    break;

                case 1: 
                    aptr = tree->left;

                    if (aptr->balance == 1) { // LL Rotation
                        printf("Left to Left Rotation\n");
                        tree->left = aptr->right;
                        aptr->right = tree;
                        tree->balance = 0;
                        aptr->balance = 0;
                        tree = aptr;
                    } else { // LR Rotation
                        printf("Left to Right Rotation\n");
                        bptr = aptr->right;
                        aptr->right = bptr->left;
                        bptr->left = aptr;
                        tree->left = bptr->right;
                        bptr->right = tree;

                        if (bptr->balance == 1) {
                            tree->balance = -1;
                        } else {
                            tree->balance = 0;
                        }
                        if (bptr->balance == -1) {
                            aptr->balance = 1;
                        } else {
                            aptr->balance = 0;
                        }
                        bptr->balance = 0;
                        tree = bptr;
                    }
                    *ht_inc = FALSE;
                    break;
            }
        }
    }

    
    else if (data > tree->data) {
        tree->right = insert(data, tree->right, ht_inc);
        if (*ht_inc) { 
            switch (tree->balance) {
                case 1: 
                    tree->balance = 0;
                    *ht_inc = FALSE;
                    break;

                case 0: 
                    tree->balance = -1;
                    break;

                case -1: 
                    aptr = tree->right;

                    if (aptr->balance == -1) { // RR Rotation
                        printf("Right to Right Rotation\n");
                        tree->right = aptr->left;
                        aptr->left = tree;
                        tree->balance = 0;
                        aptr->balance = 0;
                        tree = aptr;
                    } else { // RL Rotation
                        printf("Right to Left Rotation\n");
                        bptr = aptr->left;
                        aptr->left = bptr->right;
                        bptr->right = aptr;
                        tree->right = bptr->left;
                        bptr->left = tree;

                        if (bptr->balance == -1) {
                            tree->balance = 1;
                        } else {
                            tree->balance = 0;
                        }
                        if (bptr->balance == 1) {
                            aptr->balance = -1;
                        } else {
                            aptr->balance = 0;
                        }
                        bptr->balance = 0;
                        tree = bptr;
                    }
                    *ht_inc = FALSE;
                    break;
            }
        }
    }
    return tree;
}




struct node *delete(int data, struct node *tree, bool *ht_inc) {
    if (tree == NULL) {

        printf("\nValue not found\n");
        return tree;
    }

    struct node *ptr, *aptr, *bptr;

    if (data < tree->data) {
        tree->left = delete(data, tree->left, ht_inc);

    } else if (data > tree->data) {
        tree->right = delete(data, tree->right, ht_inc);

    } else {                   //if the node is found

        if (tree->left && tree->right) { 
            ptr = findLargestElement(tree->left);
            tree->data = ptr->data;
            tree->left = delete(ptr->data, tree->left, ht_inc);

        } else {
            ptr = tree;
            
            if (tree->left != NULL) {
                tree = tree->left;

            } else {
                tree = tree->right;
            }

            free(ptr);
            *ht_inc = TRUE;
        }
    }

        
    if (*ht_inc && tree != NULL) {             // balances the tree after deleting a node
        switch (tree->balance) {
            case 1: // Left heavy
                aptr = tree->left;
                if (aptr == NULL) break;

                if (aptr->balance >= 0) {             // R0 Rotation
                    printf("R0 Rotation\n");
                    tree->left = aptr->right;
                    aptr->right = tree;

                    if (aptr->balance == 0) {
                        tree->balance = 1;
                        aptr->balance = -1;
                        *ht_inc = FALSE;

                    } else {
                        tree->balance = 0;
                        aptr->balance = 0;
                    }
                    tree = aptr;

                } else {                         // R-1 Rotation 
                    printf("R-1 Rotation\n");
                    bptr = aptr->right;
                    if (bptr == NULL) break;

                    aptr->right = bptr->left;
                    bptr->left = aptr;
                    tree->left = bptr->right;
                    bptr->right = tree;

                    switch (bptr->balance) {
                        case 1:
                            tree->balance = -1;
                            aptr->balance = 0;
                            break;

                        case -1:
                            tree->balance = 0;
                            aptr->balance = 1;
                            break;

                        default:
                            tree->balance = 0;
                            aptr->balance = 0;
                            break;
                    }
                    bptr->balance = 0;
                    tree = bptr;
                }
                break;

            case -1:                    // R1 Rotation
                aptr = tree->right;
                if (aptr == NULL) break;

                printf("R1 Rotation\n");
                tree->right = aptr->left;
                aptr->left = tree;
                tree->balance = 0;
                aptr->balance = 0;
                tree = aptr;
                break;

            case 0:                  // the tree is already balanced
                tree->balance = 1;
                *ht_inc = FALSE;
                break;
        }
    }

    return tree;
}



void display(struct node *ptr, int level) {       //displays the code
    int i;

    if (ptr != NULL) {
        display(ptr->right, level + 1);
        
        for (i = 0; i < level; i++) {
            printf("   ");
        }
            
        printf("%d\n", ptr->data);
        display(ptr->left, level + 1);
    }
}


void inorder(struct node *ptr) {
    if (ptr != NULL) {
        inorder(ptr->left);
        printf("%d ", ptr->data);
        inorder(ptr->right);
    }
}



int main() {
    bool ht_inc, ht_dec;
    int data, num;
    struct node *root = NULL;

    while (1) {

        printf("\n1.Insert\n2.Display\n3.Delete\n4.Quit\nEnter your option: ");
        scanf("%d", &num);

        if (num == 1) {

            printf("Enter your value to be added: ");
            scanf("%d", &data);
            root = insert(data, root, &ht_inc);

        } else if (num == 2) {

            display(root, 1);

        } else if (num == 3) {

            printf("Enter your value to be delete: ");
            scanf("%d", &data);
            root = delete(data, root, &ht_dec);

        } else if (num == 4) {

            exit(0);

        } else {

            printf("Invalid\n");
        }
    }
}