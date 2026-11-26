/*documentation :-

Name :- kushal kumar
start date :- 8/12/2025
description :-  the project name is address book.This project about saving , editing ,
                viewing and deleting the contacts info in our database.

*/

#include <stdio.h>
#include "contact.h"



int main()
{
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do
    {
        printf("\n");
        printf("----------------------------------------------------");
        printf("\n **************** "RESET);
        printf("Address Book Menu");
        printf(" ****************\n");
        printf("----------------------------------------------------");
        printf("\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contacts\n");
        printf("5. List all contact\n");
        printf("6. Save and Exit\n");
        printf("----------------------------------------------------\n");
        printf("Enter your choice : ");
        scanf("%d", &choice);
        printf("\n");
        printf("----------------------------------------------------\n");

        switch (choice)
        {
        case 1:
            createContact(&addressBook);
            break;
        case 2:
            searchContact(&addressBook);
            break;
        case 3:
            editContact(&addressBook);
            break;
        case 4:
            deleteContact(&addressBook);
            break;
        case 5:
            listContacts(&addressBook);
            break;
        case 6:
            saveContactsToFile(&addressBook);
            printf("\n");
            design_g();
            printf(GREEN"Saving and Exiting...\n"RESET);
            design_g();
            break;

        default:
            design_r();
            printf(RED"Invalid choice. Please try again.\n"RESET);
            design_r();
        }
    } while (choice != 6);

    return 0;
}
