//2025 Oskar Ali

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "lab_lists.h"


// I put the struct node code in the header file so that it can be used in the main file and the functions file.


void display(struct node *start)
{
    
    if(start == NULL) {         // checks if the first node is NULL then the directory is empty. 
        printf("There are no contacts in the directory!");
        return;

    }

    struct node *ptr = start;
    int count = 1;

    printf("Phone Directory:\n");

    while(ptr != NULL) {

        printf("%d. number: %s , name: %s %s\n", count++, ptr->phone_num, ptr->first_name, ptr->last_name);
        ptr = ptr->next;
    }
}



int insert_record(struct node **start)
{
    struct node *new_node = malloc(sizeof(struct node));
    if(new_node == NULL) {                  // memory allocation failed
        printf("Failed!");
        return -1;
    }

    printf("Enter number: ");
    scanf("%29s", new_node->phone_num);
    if(strlen(new_node->phone_num) == 0) {  
        printf("Empty input phone number!");      
        free(new_node);
        return -1;
    }

    printf("Enter first name: ");
    scanf("%29s", new_node->first_name);
    if(strlen(new_node->first_name) == 0) {
        printf("Empty input first name!");
        free(new_node);
        return -1;
    }

    printf("Enter last name: ");
    scanf("%29s", new_node->last_name);
    if(strlen(new_node->last_name) == 0) {
        printf("Empty input last name!");
        free(new_node);
        return -1;
    }


    struct node *current = *start;

    while(current) {                       // a while loop to check if there is a duplicate phone number
        if(strcmp(current->phone_num, new_node->phone_num)==0) {
            free(new_node);
            return -1;
        }

        current = current->next;          //current becomes the next node if no duplicates were found and checks the next node
    }

    new_node->next = *start;    //inserts the new one at the beginning
    *start = new_node;

    return 0;
}



int delete_record(struct node **start) 
{
    struct node *current = *start;
    struct node *previous = NULL;

    if(*start == NULL) {
        printf("EMPTY list!");
        return -1;
    }

    char phone_num[30];

    printf("Enter number to delete: ");
    scanf("%29s", phone_num);

    while(current != NULL) {          // goes through the list to find if there is a matching phone number
        if(strcmp(current->phone_num, phone_num) == 0) {
            
            if(previous == NULL) {           // if the node to be deleted is the first one in the list
                *start = current->next;
            } 
            
            else {             // anything other than the first node

                previous->next = current->next;         // the one to be deleted becomes the node afterwards
            }                                           // Ex: node1 (previous) , node2 (current), node3 (current->next) ---   previous->next(node2) becomes current->next(node3)

            free(current);
            return 0;
        }

        previous = current;              // if no matching number was found, move up one step and checks the next one
        current = current->next;

    }

    return -1;                  // if no matching number was found the program is unsuccessful

}




struct node *query_directory(struct node *start, int option)
{
    struct node *current = start;

    if(start == NULL) {
        printf("EMPTY! list");
        return NULL;
    }

    if(option ==1) {
        char phone_num[30];
        printf("Enter number: ");
        scanf("%29s", phone_num);

        while(current) {                 // checks numbers in directory
            if(strcmp(current->phone_num, phone_num) == 0) {
                return current;           
            }

            current = current->next;  
        }

    } else if(option == 2) {
        char first_name[30];
        printf("Enter first name: ");
        scanf("%29s", first_name);

        while(current) {                 // checks all the names in the list
            if(strcmp(current->first_name, first_name) == 0) {
                return current;           
            }

            current = current->next;  
        }

    } else {
        printf("Invalid option!\n");
        return NULL;
        
    }

    return NULL;

}



void delete_directory(struct node **start)
{
    struct node *current = *start;
    struct node *temporary;              // adding a temporary pointer which will be deleted after it stores the current nodes data

    while(current) {

        temporary = current;
        current = current->next;          // the current node which is now stored in temporary gets freed and the current becomes the next node in the list
        free(temporary);
    }

    *start = NULL;       // sets the start pointer to NULL
    
    printf("All records deleted!\n");

}