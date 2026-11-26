#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100
#define RESET "\033[0m"
#define BLACK "\033[0;30m"
#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define YELLOW "\033[0;33m"
#define BLUE "\033[0;34m"
#define MAGENTA "\033[0;35m"
#define CYAN "\033[0;36m"
#define WHITE "\033[0;37m"

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[100];
    int contactCount;
} AddressBook;


void createContact(AddressBook *addressBook);
int searchContact(AddressBook *addressBook);
int editContact(AddressBook *addressBook);
int deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *AddressBook);
int validate_name(char *new_name);
int validate_phone(char *new_phone,AddressBook *addressBook);
int validate_mail(char *new_mail,AddressBook *addressBook);
int check_name(AddressBook *addressBook);
int check_phone(AddressBook *addressBook);
int check_mail(AddressBook *addressBook);
int edit_name(AddressBook *addressBook,int count);
int edit_phone(AddressBook *addressBook,int count);
int edit_mail(AddressBook *addressBook,int count);
int check_sl(AddressBook *addressBook,int arr[],int size);
void design();
void design_g();
void design_r();

#endif
