
#ifndef LAB_LISTS_H 
#define LAB_LISTS_H


struct node
{
    char phone_num[30];
    char first_name[30];
    char last_name[30];
    struct node *next;
};

//Displays all records in the telephone directory.
void display(struct node *start);


//Inserts a new record at the beginning of the directory.
int insert_record(struct node **start);


// Deletes a record with the given phone no. from user.
int delete_record(struct node **start);


// Queries the directory by the given phone no. or name from user.
struct node *query_directory(struct node *start, int option);


// Deletes all records in the telephone directory
void delete_directory(struct node **start);
#endif // LAB_LISTS_H