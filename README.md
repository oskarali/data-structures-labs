# Data Structures Labs

My own implementations of core data structures and algorithms (course labs).  
Each lab is placed in its own folder.

## Labs
- **Lab 1: Linked Lists** (`lab1-linked-lists`)  
  Phonebook using a singly linked list (add/remove/search/list).

- **Lab 2: Stacks and Queues** (`lab2-stacks-queues`)  
  1) Parenthesis checker using a stack (array).  
  2) Printer simulation using a queue (linked list).

- **Lab 3: Binary Trees (AVL)** (`lab3-binary-trees`)  
  AVL tree deletion + rebalancing using rotations.

- **Lab 4: Multi-way Trees (B-tree)** (`lab4-multiway-trees`)  
  B-tree search (includes pseudocode + implementation).

- **Lab 5: Heaps (Priority Queue)** (`lab5-heaps`)  
  Printer simulation using a priority queue implemented with a min-heap (array).

- **Lab 6: Graphs (Dijkstra)** (`lab6-graphs`)  
  Weighted graph + Dijkstra using a min-heap priority queue.

## Build/Run
Run each lab from its own folder. Example (C):
```bash
gcc -Wall -Wextra -pedantic -std=c11 *.c -o program
./program
