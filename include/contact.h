// #ifndef CONTACT_H
// #define CONTACT_H

// #define MAX_CONTACTS 100

// typedef struct {
//     char name[50];
//     char phone[20];
//     char email[50];
// } Contact;

// typedef struct {
//     Contact contacts[MAX_CONTACTS];
//     int contactCount;
// } AddressBook;

// void createContact(AddressBook *addressBook);
// void searchContact(AddressBook *addressBook);
// void editContact(AddressBook *addressBook);
// void deleteContact(AddressBook *addressBook);
// void listContacts(AddressBook *addressBook, int sortCriteria);
// void initialize(AddressBook *addressBook);
// void saveContactsToFile(AddressBook *AddressBook);

// #endif
#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100
#define NAME_LEN     50
#define PHONE_LEN    15
#define EMAIL_LEN    50
#define DATA_FILE    "data/contacts.csv"

typedef struct {
    char name[NAME_LEN];
    char phone[PHONE_LEN];
    char email[EMAIL_LEN];
} Contact;

#endif