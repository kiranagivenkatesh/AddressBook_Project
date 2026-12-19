#include "contact.h"

//--------------------------------- Initilize Contacts --------------------------------------------------------------

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    FILE *fptr = fopen("contacts.txt", "r");
    if (fptr == NULL)
    {
        return; // No existing file; start with an empty address book
    }

    while (!feof(fptr))
    {
        int result = fscanf(fptr, "%29[^,],%10[^,],%49[^\n]\n",
                            addressBook->contacts[addressBook->contactCount].name,
                            addressBook->contacts[addressBook->contactCount].phone,
                            addressBook->contacts[addressBook->contactCount].email);

        if (result != 3)
        {
            break;
        }
        addressBook->contactCount++;
    }
    fclose(fptr);
}

//--------------------------------- List Contacts --------------------------------------------------------------

void listContacts(AddressBook *addressBook)
{
    printf("\n--------------------------------------------------------------------------\n");
    printf("%-5s       %-20s %-15s    %-30s\n", "Sl.no", "Name", "Phoneno", "E-mail");
    printf("---------------------------------------------------------------------------\n");

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%-5d     %-20s  %-15s %-30s\n",
               i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
    printf("---------------------------------------------------------------------------\n");
}

//--------------------------------- Create Contact --------------------------------------------------------------

void createContact(AddressBook *addressBook)
{
    if (addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Address book is full.\n");
        return;
    }

    char name[30];
    char phone_no[11];
    char e_mail[50];

    int attempt1 = 0;
    while (attempt1 < 3)
    {
        printf("\nEnter the name: ");
        scanf(" %[^\n]", name);

        if (!name_present(addressBook, name))
        {
            attempt1++;
            continue;
        }
        if (!validate_name(name))
        {
            attempt1++;
            continue;
        }
        break;
    }
    if (attempt1 == 3)
    {
        printf("\n\033[31mMaximum attempts reached. Exiting...\033[0m\n");
        return;
    }

    int attempt2 = 0;
    while (attempt2 < 3)
    {
        printf("\nEnter the phone number: ");
        scanf(" %s", phone_no);

        if (!phoneno_present(addressBook, phone_no))
        {
            attempt2++;
            continue;
        }
        if (!validate_phoneno(phone_no))
        {
            attempt2++;
            continue;
        }
        break;
    }
    if (attempt2 == 3)
    {
        printf("\n\033[31mMaximum attempts reached. Exiting...\033[0m\n");
        return;
    }

    int attempt3 = 0;
    while (attempt3 < 3)
    {
        printf("\nEnter the e-mail: ");
        scanf(" %[^\n]", e_mail);

        if (!email_present(addressBook, e_mail))
        {
            attempt3++;
            continue;
        }
        if (!validate_email(e_mail))
        {
            attempt3++;
            continue;
        }
        break;
    }
    if (attempt3 == 3)
    {
        printf("\n\033[31mMaximum attempts reached. Exiting...\033[0m\n");
        return;
    }

    strcpy(addressBook->contacts[addressBook->contactCount].name, name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, phone_no);
    strcpy(addressBook->contacts[addressBook->contactCount].email, e_mail);
    addressBook->contactCount++;

    printf("\n\033[32mcontact added successfully!\033[0m\n");
}

//--------------------------------- Search contact --------------------------------------------------------------

void searchContact(AddressBook *addressBook)
{

    while (1)
    {
        int choice;
        printf("\nSearch contact Menu:\n");
        printf("1. Search by name\n");
        printf("2. Search by phoneno\n");
        printf("3. Search by e-mail\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            search_by_name(addressBook);
            break;
        case 2:
            search_by_phone(addressBook);
            break;
        case 3:
            search_by_email(addressBook);
            break;
        case 4:
            return;
        default:
            printf("\033[33m\nInvalid choice. Please try again.\033[0m\n");
        }
    }
}

void search_by_name(AddressBook *addressBook)
{
    int attempt = 0;
    while (attempt < 3)
    {
        char name[100];
        printf("\nEnter name to search: ");
        scanf(" %[^\n]", name);

        printf("\n--------------------------------------------------------------------------\n");
        printf("%-5s       %-20s %-15s    %-30s\n", "Sl.no", "Name", "Phoneno", "E-mail");
        printf("--------------------------------------------------------------------------\n");

        int flag = 0;
        int j = 1;
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcasestr(addressBook->contacts[i].name, name) != NULL)
            {
                flag = 1;
                printf("%-5d     %-20s  %-15s %-30s\n",
                       j++,
                       addressBook->contacts[i].name,
                       addressBook->contacts[i].phone,
                       addressBook->contacts[i].email);
            }
        }
        printf("--------------------------------------------------------------------------\n");
        printf("\n\033[34m%d contact(s) found with the name\033[0m\n", j - 1);

        if (flag == 1)
        {
            return;
        }
        printf("\n\033[31mInvalid name: Contact not found\ntry again...\033[0m\n");
        attempt++;
    }
    printf("\n\033[31mMaximum attempts reached. Exiting...\033[0m\n");
}

void search_by_phone(AddressBook *addressBook)
{
    int attempt = 0;
    while (attempt < 3)
    {
        char phone[100];
        printf("\nEnter phone to search: ");
        scanf(" %[^\n]", phone);

        int flag = 0;
        printf("\n--------------------------------------------------------------------------\n");
        printf("%-5s       %-20s %-15s    %-30s\n", "Sl.no", "Name", "Phoneno", "E-mail");
        printf("--------------------------------------------------------------------------\n");
        int j = 1;
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strstr(addressBook->contacts[i].phone, phone) != NULL)
            {
                flag = 1;
                printf("%-5d     %-20s  %-15s %-30s\n",
                       j++,
                       addressBook->contacts[i].name,
                       addressBook->contacts[i].phone,
                       addressBook->contacts[i].email);
            }
        }
        printf("--------------------------------------------------------------------------\n");
        printf("\n\033[34m%d contact(s) found with the phone number\033[0m\n", j - 1);
        if (flag == 1)
        {
            return;
        }
        printf("\n\033[31mInvalid phone: Contact not found\ntry again...\033[0m\n");
        attempt++;
    }
    printf("\n\033[31mMaximum attempts reached. Exiting...\033[0m\n");
}

void search_by_email(AddressBook *addressBook)
{
    int attempt = 0;
    while (attempt < 3)
    {
        char email[100];
        printf("\nEnter email to search: ");
        scanf(" %[^\n]", email);

        int flag = 0;
        printf("\n--------------------------------------------------------------------------\n");
        printf("%-5s       %-20s %-15s      %-30s\n", "Sl.no", "Name", "Phoneno", "E-mail");
        printf("--------------------------------------------------------------------------\n");
        int j = 1;
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcasestr(addressBook->contacts[i].email, email) != NULL)
            {
                flag = 1;
                printf("%-5d     %-20s  %-15s %-30s\n",
                       j++,
                       addressBook->contacts[i].name,
                       addressBook->contacts[i].phone,
                       addressBook->contacts[i].email);
            }
        }
        printf("--------------------------------------------------------------------------\n");
        printf("\n\033[34m%d contact(s) found with the email\033[0m\n", j - 1);

        if (flag == 1)
        {
            return;
        }
        printf("\n\033[31mInvalid email: Contact not found\ntry again...\033[0m\n");
        attempt++;
    }
    printf("\n\033[31mMaximum attempts reached. Exiting...\033[0m\n");
}

//--------------------------------- Edit Contact --------------------------------------------------------------

void editContact(AddressBook *addressBook)
{
    int attempts = 0;
    while (attempts < 2)
    {
        int serialno = 0;
        char name[30];
        printf("\nEnter name to edit: ");
        scanf(" %[^\n]", name);

        int flag = 0;
        printf("\n--------------------------------------------------------------------------\n");
        printf("%-5s       %-20s %-15s    %-30s\n", "Sl.no", "Name", "Phoneno", "E-mail");
        printf("--------------------------------------------------------------------------\n");
        int j = 1;
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcasestr(addressBook->contacts[i].name, name) != NULL)
            {
                flag = 1;
                printf("%-5d     %-20s  %-15s %-30s\n",
                       j++,
                       addressBook->contacts[i].name,
                       addressBook->contacts[i].phone,
                       addressBook->contacts[i].email);
            }
        }
        printf("--------------------------------------------------------------------------\n");
        if (flag == 1)
        {
            printf("Enter serialno to edit the contact: ");
            scanf("%d", &serialno);

            int count = 0;
            for (int i = 0; i < addressBook->contactCount; i++)
            {
                if (strcasestr(addressBook->contacts[i].name, name) != NULL)
                {
                    count++;
                    if (count == serialno)
                    {
                        int index = i;
                        while (1)
                        {
                            printf("\nEdit menu:\n");
                            printf("1. Edit Name\n");
                            printf("2. Edit phone\n");
                            printf("3. Edit E-mail\n");
                            printf("4. Edit All\n");
                            printf("5. Exit\n");

                            int choice;
                            printf("Enter your choice: ");
                            scanf("%d", &choice);

                            switch (choice)
                            {
                            case 1:
                                edit_name(addressBook, index);
                                break;
                            case 2:
                                edit_phone(addressBook, index);
                                break;
                            case 3:
                                edit_email(addressBook, index);
                                break;
                            case 4:
                                edit_All(addressBook, index);
                                break;
                            case 5:
                                return;
                            default:
                                printf("\033[33m\nInvalid choice. Please try again.\033[0m\n");
                            }
                        }
                    }
                }
            }
        }
        printf("\033[33mContact not found. Please try again.\033[0m\n");
        attempts++;
    }
    printf("\n\033[31mMaximum attempts reached. Exiting...\033[0m\n");
}

void edit_name(AddressBook *addressBook, int index)
{
    int attempt = 0;
    while (attempt < 2)
    {
        char name[30];
        printf("\nEnter new name: ");
        scanf(" %[^\n]", name);

        if (!name_present(addressBook, name))
        {
            attempt++;
            continue;
        }
        if (!validate_name(name))
        {
            attempt++;
            continue;
        }
        strcpy(addressBook->contacts[index].name, name);
        printf("\033[32mName Edited successfully\033[0m\n");
        return;
    }
    printf("\n\033[31mMaximum attempts reached. Exiting...\033[0m\n");
}

void edit_phone(AddressBook *addressBook, int index)
{
    int attempt = 0;
    while (attempt < 2)
    {
        char phone[11];
        printf("\nEnter new phoneno: ");
        scanf(" %s", phone);

        if (!phoneno_present(addressBook, phone))
        {
            attempt++;
            continue;
        }
        if (!validate_phoneno(phone))
        {
            attempt++;
            continue;
        }
        strcpy(addressBook->contacts[index].phone, phone);
        printf("\033[32mPhone number edited successfully\033[0m\n");
        return;
    }
    printf("\n\033[31mMaximum attempts reached. Exiting...\033[0m\n");
}

void edit_email(AddressBook *addressBook, int index)
{
    int attempt = 0;
    while (attempt < 2)
    {
        char email[30];
        printf("\nEnter new email: ");
        scanf(" %[^\n]", email);

        if (!email_present(addressBook, email))
        {
            attempt++;
            continue;
        }
        if (!validate_email(email))
        {
            attempt++;
            continue;
        }
        strcpy(addressBook->contacts[index].email, email);
        printf("\033[32mEmail Edited successfully\033[0m\n");
        return;
    }
    printf("\n\033[31mMaximum attempts reached. Exiting...\033[0m\n");
}

void edit_All(AddressBook *addressBook, int index)
{
    int attempt1 = 0;
    int attempt2 = 0;
    int attempt3 = 0;

    char name[30];
    char phone[11];
    char email[30];

    while (attempt1 < 3)
    {
        printf("\nEnter new name: ");
        scanf(" %[^\n]", name);

        if (!name_present(addressBook, name))
        {
            attempt1++;
            continue;
        }
        if (!validate_name(name))
        {
            attempt1++;
            continue;
        }
        break;
    }
    if (attempt1 == 3)
    {
        printf("\n\033[31mMaximum attempts reached. Exiting...\033[0m\n");
        return;
    }

    while (attempt2 < 3)
    {
        printf("\nEnter new phone number: ");
        scanf(" %s", phone);

        if (!phoneno_present(addressBook, phone))
        {
            attempt2++;
            continue;
        }
        if (!validate_phoneno(phone))
        {
            attempt2++;
            continue;
        }
        break;
    }
    if (attempt2 == 3)
    {
        printf("\n\033[31mMaximum attempts reached. Exiting...\033[0m\n");
        return;
    }

    while (attempt3 < 3)
    {
        printf("\nEnter new email: ");
        scanf(" %[^\n]", email);

        if (!email_present(addressBook, email))
        {
            attempt3++;
            continue;
        }
        if (!validate_email(email))
        {
            attempt3++;
            continue;
        }
        break;
    }
    if (attempt3 == 3)
    {
        printf("\n\033[31mMaximum attempts reached. Exiting...\033[0m\n");
        return;
    }

    printf("\033[32mContact Edited successfully\033[0m\n");
    strcpy(addressBook->contacts[index].email, email);
    strcpy(addressBook->contacts[index].phone, phone);
    strcpy(addressBook->contacts[index].name, name);
}

//--------------------------------- Delete Contact --------------------------------------------------------------

void deleteContact(AddressBook *addressBook)
{
    int attempt = 0;
    while (attempt < 2)
    {
        char name[30];
        printf("\nEnter name to delete: ");
        scanf(" %[^\n]", name);

        int index = 0;
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcasecmp(addressBook->contacts[i].name, name) == 0)
            {
                for (int j = i; j < addressBook->contactCount - 1; j++)
                {
                    addressBook->contacts[j] = addressBook->contacts[j + 1];
                }
                printf("\033[32mContact deleted successfully\033[0m\n");
                addressBook->contactCount--;
                return;
            }
        }
        attempt++;
        printf("\n\033[31mInvalid name: Contact not found\ntry again...\033[0m\n");
    }
    printf("\n\033[31mMaximum attempts reached. Exiting...\033[0m\n");
}

//--------------------------------- save Contacts To File --------------------------------------------------------------

void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fptr = fopen("contacts.txt", "w");
    if (fptr == NULL)
    {
        printf("Unable to open contacts.txt\n");
        return;
    }

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fptr, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }
    fclose(fptr);
}

//--------------------------------- Validations --------------------------------------------------------------

int name_present(AddressBook *addressBook, char name[])
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcasecmp(addressBook->contacts[i].name, name) == 0)
        {
            printf("\033[31mName already exists: enter a different name\033[0m\n");
            return 0;
        }
    }
    return 1;
}

int validate_name(char *name)
{
    for (int i = 0; name[i]; i++)
    {
        if (!(isalpha(name[i]) || isspace(name[i])))
        {
            printf("\033[31mInvalid name: name must contain only alphabets and space\033[0m\n");
            return 0;
        }
    }
    return 1;
}

int phoneno_present(AddressBook *addressBook, char phoneno[])
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcasecmp(addressBook->contacts[i].phone, phoneno) == 0)
        {
            printf("\033[31mPhone number already exists: enter a different phone number\033[0m\n");
            return 0;
        }
    }
    return 1;
}

int validate_phoneno(char *phone_no)
{
    if (strlen(phone_no) != 10)
    {
        printf("\033[31mInvalid phoneno: phone number must contain 10 digits\033[0m\n");
        return 0;
    }

    for (int i = 0; phone_no[i]; i++)
    {
        if (!isdigit(phone_no[i]))
        {
            printf("\033[31mInvalid phoneno: phone number must contain only digits\033[0m\n");
            return 0;
        }
    }
    return 1;
}

int email_present(AddressBook *addressBook, char e_mail[])
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcasecmp(addressBook->contacts[i].email, e_mail) == 0)
        {
            printf("\033[31mEmail already exists: enter a different email\033[0m\n");
            return 0;
        }
    }
    return 1;
}

int validate_email(char *e_mail)
{
    char *at = strchr(e_mail, '@');
    if (at == NULL || strchr(at + 1, '@') != NULL)
    {
        printf("\033[31mInvalid E-mail: E-mail must contain exactly one @\033[0m\n");
        return 0;
    }

    if (at == e_mail || !isalpha(at[1]))
    {
        printf("\033[31mInvalid E-mail: Before @ and after @ atleast 1 alphabet must be present\033[0m\n");
        return 0;
    }

    int len = strlen(e_mail);
    if (len < 4 || strcmp(e_mail + len - 4, ".com") != 0)
    {
        printf("\033[31mInvalid E-mail: E-mail must end with .com\033[0m\n");
        return 0;
    }
    return 1;
}