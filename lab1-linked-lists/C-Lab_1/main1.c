//2025 Oskar Ali

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lab_lists.h"


int main()
{
    struct node *start = NULL;      // initializes the list as empty
    int opt;
    struct node *result;
    int num;

    do {

        printf("\n| Phone Directory |\n");
        printf("1. Display Records\n");
        printf("2. Add Record\n");
        printf("3. Delete Record\n");
        printf("4. Query Record\n");
        printf("5. Delete All Records\n");
        printf("6. Exit\n");
        
        printf("Enter your choice: ");
        if(scanf("%d", &opt) != 1) {
            printf("Invalid input\n");
            while(getchar() != '\n');
            continue;
        }

        switch (opt) {
            case 1: do{

                display(start);

                printf("\nPress 0 to go back to the main menu: ");
                scanf("%d", &num);

                } while(num == 1);
                break;



            case 2: do{
                if(insert_record(&start) == 0) {

                    printf("\nRecord added successfully!\n");

                }else {
                    printf("Record not added, duplicate found\n");
                }
                printf("Do you want to add another record? (1 for yes, 0 for no): ");
                scanf("%d", &num);
                
                } while(num == 1);
                break;



            case 3: do{

                if(delete_record(&start) == 0) {
                    
                    printf("Record deleted successfully\n");
                }else {

                    printf("\nRecord not found. Deletion failed.\n");
                }

                printf("Do you want to delete another record? (1 for yes, 0 for no): ");
                scanf("%d", &num);

                } while(num == 1);
                break;



            case 4: do{
                printf("Query by:\n");
                printf("1. Phone number\n");
                printf("2. First Name\n");
                printf("Enter your choice: ");
                scanf("%d", &opt);

                result = query_directory(start, opt);

                if(result) {

                    printf("Record found!\n");
                    printf("Phone number: %s, Name: %s %s\n", result->phone_num, result->first_name, result->last_name);

                } else {

                    printf("\nRecord not found!\n");

                } 
                printf("Do you want to search for another record? (1 for yes, 0 for no): ");
                scanf("%d", &num);

                } while(num == 1);
                break;



            case 5:
                delete_directory(&start);
                break;


            case 6:
                delete_directory(&start);
                printf("Exiting!\n");
                break;


            default:
                printf("Invalid choice, try again\n");
        }

    }while(opt != 6);

    return 0;

}