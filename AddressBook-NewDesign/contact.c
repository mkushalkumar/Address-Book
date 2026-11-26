#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"

void listContacts(AddressBook *addressBook)
{
    // Sort contacts based on the chosen criteria.
    int check_char;
    int sl = 1; // to define SL.number.
    printf("\n");
    design();
    printf(" ******************* ");
    printf("LIST OF CONTACTS ");//to print tilte
    printf(" ********************\n");
    design();
    printf("%-6s\t%-8s\t%-4s\t %-4s\n", "SL NO", "NAME", "PHONE NUMBER", "EMAIL ID");//to print sub title
    design();

    for (check_char = 65; check_char <= 90; check_char++)//to sort alphabet order 
    {
        for (int i = 0; i <= addressBook->contactCount; i++)//to check all name in database.
        {
            if (check_char == addressBook->contacts[i].name[0])//check first character in name to sort.
            {

                printf("%-6d\t%-8s\t%-4s\t %-4s\n", sl, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                sl++;
            }
        }
    }
    design();
    printf("\n");
}

void initialize(AddressBook *addressBook)
{
    // Load contacts from file during initialization (After files)
    // loadContactsFromFile(addressBook);
    addressBook->contactCount = 0;
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS);              // Exit the program
}

void createContact(AddressBook *addressBook)
{
    /* Define the logic to create a Contacts */
    char new_name[50];
    char new_phone[20];
    char new_mail[50];
    do//to create name.
    {
        printf("\nEnter The Name : \n");
        scanf(" %[^\n]", new_name);
        if (new_name[0] >= 'a' && new_name[0] <= 'z')
        {
            new_name[0] = new_name[0] - 32;
        }
    } while (validate_name(new_name) == 0);//function call to validate the name.

    do//to create the phone number
    {
        printf("\nEnter The phone number : \n");
        scanf(" %[^\n]", new_phone);
    } while (validate_phone(new_phone, addressBook) == 0);//function call to validate the phone number

    do//to create mail id.
    {
        printf("\nEnter The Email ID : \n");
        scanf(" %[^\n]", new_mail);
    } while (validate_mail(new_mail, addressBook) == 0);//function to validate the email id.

    strcpy(addressBook->contacts[addressBook->contactCount].name, new_name);//to store the created name in address book structure base.
    strcpy(addressBook->contacts[addressBook->contactCount].phone, new_phone);//to store the created phone number in address book structure data base.
    strcpy(addressBook->contacts[addressBook->contactCount].email, new_mail);//to store the created mail id in address book structure base.
    addressBook->contactCount++;//to add on the count of data base.

    printf("\n");
    design_g();
    printf(GREEN"Contacts Saved Successfully \n"RESET);
    design_g();
}

int searchContact(AddressBook *addressBook)
{
    /* Define the logic for search */
    int choice;//defined variable to enter choice

    do//to search contact by the choice
    {
        //menu list for search contact.
        printf("\n");
        printf("----------------------------------------------------");
        printf("\n **************** ");
        printf("SEARCH By :");
        printf(" ****************\n");
        printf("----------------------------------------------------");
        printf("\n");

        printf("1.Name\n");
        printf("2.Phone Number\n");
        printf("3.Email\n");
        printf("4.Exit\n");

        printf("----------------------------------------------------");
        printf("\nEnter your choice :");
        scanf("%d", &choice);//to enter the choice
        // printf("\n");
        printf("\n----------------------------------------------------\n");

        switch (choice)
        {
        case 1:
            return (check_name(addressBook));//function call to search by name.
            break;

        case 2:
            return (check_phone(addressBook));//function call to search by phone number.
            break;

        case 3:
            return (check_mail(addressBook));//function call to search by mail id.
            break;

        case 4:
            return -1; // to exit purpose.
            break;

        default:
            design_r();
            printf(RED"Invalid choice. Please try again.\n"RESET);
            design_r();
        }
    } while (choice != 4);
}

int editContact(AddressBook *addressBook)
{
    /* Define the logic for Editcontact */
    int choice;//defined variable to enter choice.
    int count = searchContact(addressBook);// function call to search conatct what to edit.
    if (count == -1)
    {
        return 0;
    }

    do//to edit contact.
    {
        //diplay the option.
        printf("Enter what to Edit : \n");
        printf("1.Name \n");
        printf("2.Phone Number \n");
        printf("3.Email  \n");
        printf("4.Exit \n");
        printf("enter the choice\n");
        scanf("%d", &choice);//enter the choice.
        switch (choice)
        {
        case 1:
            return (edit_name(addressBook, count));// function call to edit name.
            break;

        case 2:
            return (edit_phone(addressBook, count));//function call to edit phone number.
            break;

        case 3:
            return (edit_mail(addressBook, count));//function call to edit mail id.
            break;

        default:
            design_r();
            printf(RED"Invalid choice. Please try again.\n"RESET);
            design();
        }
    } while (choice != 4);
}

int deleteContact(AddressBook *addressBook)
{
    /* Define the logic for deletecontact */
    int choice;//defined variable to enter choice.
    int count = searchContact(addressBook);//function call to search the contact to delete.
    if (count == -1)//if option not found it will return.
    {
        return 0;
    }
    for (int i = count; i < addressBook->contactCount; i++)//to delete the contact which we selected.
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }
    addressBook->contactCount--;//to decrease the count in data base after contact is deleted.

    design_g();
    printf(GREEN"Contact Deleted Successfully\n"RESET);
    design_g();
}

int validate_name(char *new_name)//function to validate if name.
{
    int i = 0;
    while (new_name[i])//validate name according to condition.
    {
        if ((new_name[i] >= 'a' && new_name[i] <= 'z') || (new_name[i] >= 'A' && new_name[i] <= 'Z') || (new_name[i] == ' ') || (new_name[i] == '.'))
        {
            i++;
        }
        else
        {
            return 0;//validation not satisfied.
        }
    }
    return 1;//validation satisfied.
}

int validate_phone(char *new_phone, AddressBook *addressBook)//function to validate if phone number.
{
    int i = 0;
    int check_phone;
    int check_ret;
    while (new_phone[i])//validate phone number according to condition.
    {
        if ((new_phone[i] >= 48) && (new_phone[i] <= 57))
        {
            i++;
        }
        else
        {
            return 0;//validation not satisfied
        }
    }
    for (check_phone = 0; check_phone < addressBook->contactCount; check_phone++)//to check whether the phone number is present in data base.
    {
        check_ret = strcmp(new_phone, addressBook->contacts[check_phone].phone);//to compare phone number in data bade.
    }
    if ((i == 10) && (check_ret != 0))
    {
        return 1;//validation satisfied.
    }
    else
    {
        return 0;//validation not satisfied.
    }
}

int validate_mail(char *new_mail, AddressBook *addressBook)
{
    int i = 0;
    
    int check;
    for(int j=0;j<addressBook->contactCount;j++)//to check whether the enter mail id is present in database.
    {
        if (strcmp(new_mail, addressBook->contacts[j].email) == 0)
        {
            return 0;
        }
    }

    char temp[8] = ".com";
    char *ret = strstr(new_mail, temp);//check if .com is present in mail id.
    char *ret1 = strchr(new_mail, '@');//check if @ is present in mail id.
    if (new_mail[0] >= 'a' && new_mail[0] <= 'z')//condition check
    {
        while (new_mail[i])
        {
            if ((new_mail[i] >= 'a' && new_mail[i] <= 'z') || (new_mail[i] == '.') || (new_mail[i] == '@') || (new_mail[i] >= 48 && new_mail[i] <= 57))
            {
                i++;
            }
            else
            {
                return 0;//validation not satisfied.
            }
        }
    }
    else
    {
        return 0;
    }
    if ((ret != NULL) && (ret1 != NULL))//validation satisfied.
    {
        return 1;
    }
}

int check_phone(AddressBook *addressBook)
{
    //to search phone number.
    char chk_number[20];
    int count = 0;
    int sl = 0;
    printf("\nEnter the PHONE NUMBER : ");
    scanf(" %s", chk_number);//to enter number that to search.
    printf("\n");
    for (int i = 0; i < addressBook->contactCount; i++)//to search phone number in data base
    {
        if (strcmp(chk_number, addressBook->contacts[i].phone) == 0)
        {
            sl = 1;
            count = i;
            break;
        }
    }

    if (sl == 0)
    {
        design_r();
        printf(RED"Match Not Found\n"RESET);
        design_r();
    }

    if (sl > 0)//phone number is found.
    {
        design();
        printf(" ******************* ");
        printf("SELECTED  CONTACT ");
        printf(" ********************\n");
        design();
        printf("%-6s\t%-8s\t%-4s\t %-4s\n", "SL NO", "NAME", "PHONE NUMBER", "EMAIL ID");
        design();

        printf("%-6d\t%-8s\t%-4s\t %-4s\n", sl + 1, addressBook->contacts[count].name, addressBook->contacts[count].phone, addressBook->contacts[count].email);
        design();
    }
    return count;
}

int check_name(AddressBook *addressBook)
{
    //search by name entered.
    char chk_name[20];

    int sl = 0;
    int count = 0;
    int size = addressBook->contactCount;
    int arr[size];
    printf("\nENTER THE NAME : ");
    scanf(" %s", chk_name);
    if (chk_name[0] >= 'a' && chk_name[0] <= 'z')
    {
        chk_name[0] = chk_name[0] - 32;
    }
    printf("\n");

    for (int i = 0; i < addressBook->contactCount; i++)//to check name is present in data base
    {
        if (strcmp(chk_name, addressBook->contacts[i].name) == 0)
        {
            count = i;
            arr[sl] = i;
            sl++;
        }
    }

    if (sl == 0)//match not found in database
    {
        design_r();
        printf(RED"Match Not Found\n"RESET);
        design_r();
        return -1;
    }

    if (sl == 1)// 1 match found and list the contact
    {
        design();
        printf(" ******************* ");
        printf("SELECTED  CONTACT ");
        printf(" ********************\n");
        design();
        printf("%-6s\t%-8s\t%-4s\t %-4s\n", "SL NO", "NAME", "PHONE NUMBER", "EMAIL ID");
        design();
        printf("%-6d\t%-8s\t%-4s\t %-4s\n", sl, addressBook->contacts[count].name, addressBook->contacts[count].phone, addressBook->contacts[count].email);
        design();
        return count;
    }

    if (sl > 1)//more than 1 match is found and list the contact.
    {
        design();
        printf(" ******************* ");
        printf("SELECTED  CONTACT ");
        printf(" ********************\n");
        design();
        printf("%-6s\t%-8s\t%-4s\t %-4s\n", "SL NO", "NAME", "PHONE NUMBER", "EMAIL ID");
        design();

        for (int j = 0; j < sl; j++)
        {
            printf("%-6d\t%-8s\t%-4s\t %-4s\n", j + 1, addressBook->contacts[arr[j]].name, addressBook->contacts[arr[j]].phone, addressBook->contacts[arr[j]].email);
        }
        design();

        count = check_sl(addressBook, arr, size);
        return count;
    }
}

int check_mail(AddressBook *addressBook)
{
    //search mail in database.
    char chk_mail[20];
    int sl = 0;
    int count;
    printf("\nENTER THE EMAIL ID : ");
    scanf(" %s", chk_mail);
    printf("\n");

    for (int i = 0; i < addressBook->contactCount; i++)//search mail id in database.
    {
        if (strcmp(chk_mail, addressBook->contacts[i].email) == 0)
        {
            sl++;
            count = i;
            break;
        }
    }

    if (sl == 0)
    {
        design_r();
        printf(RED"Match Not Found\n"RESET);
        design_r();
    }

    if (sl > 0)//match found in data base.
    {
        design();
        printf(" ******************* ");
        printf("SELECTED  CONTACT ");
        printf(" ********************\n");
        design();
        printf("%-6s\t%-8s\t%-4s\t %-4s\n", "SL NO", "NAME", "PHONE NUMBER", "EMAIL ID");
        design();

        printf("%-6d\t%-8s\t%-4s\t %-4s\n", sl + 1, addressBook->contacts[count].name, addressBook->contacts[count].phone, addressBook->contacts[count].email);
        design();
    }
    return count;
}

int edit_name(AddressBook *addressBook, int count)
{
    char new_name[50];

    do//enter name to edit and validate
    {
        printf("\nEnter The Name : \n");
        scanf(" %[^\n]", new_name);
        if (new_name[0] >= 'a' && new_name[0] <= 'z')
        {
            new_name[0] = new_name[0] - 32;
        }
    } while (validate_name(new_name) == 0);

    strcpy(addressBook->contacts[count].name, new_name);//edited name to store in database.

    design_g();
    printf(GREEN"Edited The Name Succesfully\n"RESET);
    design_g();
}

int edit_phone(AddressBook *addressBook, int count)
{
    char new_phone[20];

    do//to enter new phone number to edit.
    {
        printf("\nEnter The phone number : \n");
        scanf(" %[^\n]", new_phone);
    } while (validate_phone(new_phone, addressBook) == 0);

    strcpy(addressBook->contacts[count].phone, new_phone);//to add edited phone number in database.

    design_g();
    printf(GREEN"Edited The Phone Number Succesfully\n"RESET);
    design_g();
}

int edit_mail(AddressBook *addressBook, int count)
{
    char new_mail[50];

    do//to enter new mail id to edit.
    {
        printf("\nEnter The Email ID : \n");
        scanf(" %[^\n]", new_mail);
    } while (validate_mail(new_mail, addressBook) == 0);

    strcpy(addressBook->contacts[count].email, new_mail);//to add edited mail id in database.

    design_g();
    printf(GREEN"Edited The EMail ID Succesfully\n"RESET);
    design_g();
}

int check_sl(AddressBook *addressBook, int arr[], int size)
{
    //to select the contact by sl no.
    int sl;
    printf("Enter The SL No : ");
    scanf("%d", &sl);
    printf("\n");
    design();
    printf(" ******************* ");
    printf("SELECTED OF CONTACT ");
    printf(" ********************\n");
    design();
    printf("%-6s\t%-8s\t%-4s\t %-4s\n", "SL NO", "NAME", "PHONE NUMBER", "EMAIL ID");
    design();
    printf("%-6d\t%-8s\t%-4s\t %-4s\n", 1, addressBook->contacts[arr[sl - 1]].name, addressBook->contacts[arr[sl - 1]].phone, addressBook->contacts[arr[sl - 1]].email);
    design();
    return arr[sl - 1];
}

void design()
{
    //to print dot design.
    for (int i = 0; i < 60; i++)
    {
        printf("-");
    }
    printf("\n");
}

void design_r()
{
    //to print dot design.
    for (int i = 0; i < 60; i++)
    {
        printf(RED"-"RESET);
    }
    printf("\n");
}

void design_g()
{
    //to print dot design.
        for (int i = 0; i < 60; i++)
    {
        printf(GREEN"-"RESET);
    }
    printf("\n");
}