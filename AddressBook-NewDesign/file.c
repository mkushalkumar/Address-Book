#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook)
{
    //to move addressbook data base contact to file.
    FILE *fptr = fopen("contacts.csv", "w");
    if (fptr == NULL)
    {
        printf(RED"not found\n"RESET);
    }

    fprintf(fptr, "#%d\n", addressBook->contactCount);
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fptr, "%s,%s,%s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }

    fclose(fptr);
}

void loadContactsFromFile(AddressBook *addressBook)
{
    //to recieve contact from file to addressbook database.
    FILE *fptr = fopen("contacts.csv", "r");
    if (fptr == NULL)
    {
        printf(RED"not found\n"RESET);
    }
    fscanf(fptr, "#%d\n", &addressBook->contactCount);
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fscanf(fptr, "%[^,],%[^,],%s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
    fclose(fptr);
}
