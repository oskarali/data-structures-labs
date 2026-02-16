
struct node;


// Creates a new node of a B-tree.
struct node *createNode(int keys[], int count, struct node *children[]);



// Traverses a B-tree using "inorder".
void traverse(struct node *tree, int level);


// Searches a B-tree for a key.
struct node *search(struct node *tree, int val);
