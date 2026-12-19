#ifndef CONTACT_H
#define CONTACT_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<strings.h>

#include<ctype.h> 

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int contactCount;
} AddressBook;

void initialize(AddressBook *addressBook);
void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook);
void saveContactsToFile(AddressBook *addressBook);
//void saveAndExit(AddressBook *addressBook);

int name_present(AddressBook *addressBook,char name[]);
int phoneno_present(AddressBook* addressBook,char phone[]);
int email_present(AddressBook* addressBook,char email[]);
int validate_name(char name[]);
int validate_phoneno(char phone[]);
int validate_email(char email[]);

void search_by_name(AddressBook* addressBook);
void search_by_phone(AddressBook* addressBook);
void search_by_email(AddressBook* addressBook);

void edit_name(AddressBook* addressBook,int index);
void edit_phone(AddressBook* addressBook,int index);
void edit_email(AddressBook* addressBook,int index);
void edit_All(AddressBook * addressBook, int index);

#endif
