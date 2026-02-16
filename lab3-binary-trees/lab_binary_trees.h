
#ifndef LAB_BINARY_TREES_H 
#define LAB_BINARY_TREES_H

typedef enum
{
    FALSE,
    TRUE
} bool;


struct node;


// Inserts a new element into an AVL tree.
struct node *insert(int data, struct node *tree, bool *ht_inc);


// Displays an AVL tree.
void display(struct node *ptr, int level);


// Finds the largest element in an AVL tree.
struct node *findLargestElement(struct node *tree);



// Deletes an element from an AVL tree.
struct node *delete(int data, struct node *tree, bool *ht_inc);

#endif // LAB_BINARY_TREES_H

