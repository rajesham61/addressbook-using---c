#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
//#include "populate.h"
int findContact(AddressBook *addressBook, char *keyword);
int name_valid(char *ch);
int moblie_number(char *number);
int email_valid(char *email);
int isUniquePhone(AddressBook *addressBook, char *phone);
int isUniqueEmail(AddressBook *addressBook, char *email);


void listContacts(AddressBook *addressBook) 
{
    if (addressBook->contactCount == 0) 
    {
        printf("No contacts found.\n");
        return;
    }

    printf("\n----- Contact List -----\n");
    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        printf("Contact %d:\n", i + 1);
        printf("  Name  : %s\n", addressBook->contacts[i].name);
        printf("  Number : %s\n", addressBook->contacts[i].phone);
        printf("  Email : %s\n\n", addressBook->contacts[i].email);
    }
}    // Sort contacts based on the chosen criteria


void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;

    loadContactsFromFile(addressBook);

    printf("Address Book initialized successfully.\n");

    // Load contacts from file during initialization (After files)
    // loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS);              // Exit the program
}

void createContact(AddressBook *addressBook )
{
    /* Define the logic to create a Contacts */
    char name[50];
    while(1)
    {
        printf("Enter the name : ");
        scanf("%s", name);
        if(name_valid(name))
        {
            break;
        }
        else{
            printf("Invalid name Try again!\n");
        }
    }
    char number[20];
    while(1)
    {
        printf("Enter the Number : ");
        scanf("%s", number);
        if (!moblie_number(number))
        {
            printf("Invalid number. Try again!\n");
            continue;
        }
        if (!isUniquePhone(addressBook, number))
        {
            printf("This number already exists! Enter a different one.\n");
            continue;
        }
        break;
    }
    
    char email[50];
    while(1)
    {
        printf("Enter the Email : ");
        scanf("%s", email);
         if (!email_valid(email))
        {
            printf("Invalid email. Try again!\n");
            continue;
        }
        if (!isUniqueEmail(addressBook, email))
        {
            printf("This email already exists! Enter a different one.\n");
            continue;
        }
        break;
    }
    strcpy(addressBook->contacts[addressBook->contactCount].name,name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone,number);
    strcpy(addressBook->contacts[addressBook->contactCount].email,email);
    addressBook->contactCount++;

    printf("contact added successfully");
}

void searchContact(AddressBook *addressBook)
{
    
     int index;
     char str[100]; /* Define the logic for search */
     int found;
     do 
     {
        printf("Search Menu\n");
        printf("1. Search By Name\n");
        printf("2. Search By Number\n");
        printf("3. Search BY email\n");
        printf("Enter the Choice:\n");
        scanf("%d", &index );
        found = 0;
        switch(index)
        {
            case 1:
            printf("Enter the Name :\n");
            scanf("%s", str);
            if(!name_valid(str))
            {
                printf("Invalid Name input");
                break;
            }
            for(int i=0; i<addressBook->contactCount;i++)
            {
                if(strcmp(addressBook->contacts[i].name,str)==0)
                {
                    printf("Contact Found :\n");
                    printf("Name : %s\n", addressBook->contacts[i].name);
                    printf("Number : %s\n", addressBook->contacts[i].phone);
                    printf("Email : %s\n", addressBook->contacts[i].email);
                    found=1;
                    return;
                } 
            }
            if(!found)
            {
                printf("Contact not found\n");
            }
            break;

           case 2:
            printf("Enter the Number :\n");
            scanf("%s", str);
            if(!moblie_number(str))
            {
                printf("Invalid Number input");
                break;
            }
            for(int i=0; i<addressBook->contactCount;i++)
            {
                if(strcmp(addressBook->contacts[i].phone,str)==0)
                {
                    printf("Contact Found :\n");
                    printf("Name : %s\n", addressBook->contacts[i].name);
                    printf("Number : %s\n", addressBook->contacts[i].phone);
                    printf("Email : %s\n", addressBook->contacts[i].email);
                    found=1;
                    return;
                }
            }
            if(!found)
            {
                printf("Contact not found\n");
            }
            break; 

            case 3:
            printf("Enter the Email :\n");
            scanf("%s", str);
            if(!email_valid(str))
            {
                printf("Invalid Email input");
                break;
            }
            for(int i=0; i<addressBook->contactCount;i++)
            {
                if(strcmp(addressBook->contacts[i].email,str)==0)
                {
                    printf("Contact Found :\n");
                    printf("Name : %s\n", addressBook->contacts[i].name);
                    printf("Number : %s\n", addressBook->contacts[i].phone);
                    printf("Email : %s\n", addressBook->contacts[i].email);
                    found=1;
                    return;
                }
            }
            if(!found)
            {
                printf("Contact not found\n");
            }
            break;
        }
     }while(index!=3);

}
int findContact(AddressBook *addressBook, char *keyword) {
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].name, keyword) == 0 ||
            strcmp(addressBook->contacts[i].phone, keyword) == 0 ||
            strcmp(addressBook->contacts[i].email, keyword) == 0) 
            {
            return i;
        }
    }
    return -1;
}    
void editContact(AddressBook *addressBook)
{
    char keyword[50];
    printf("Enter contact name/number/email to edit: ");
    scanf("%s", keyword);

    int index = findContact(addressBook, keyword);
    if (index == -1) {
        printf("Contact not found!\n");
        return;
    }

    int choice;
    char newValue[50];

    printf("\nContact found:\n");
    printf("Name  : %s\n", addressBook->contacts[index].name);
    printf("Number: %s\n", addressBook->contacts[index].phone);
    printf("Email : %s\n", addressBook->contacts[index].email);

    do {
        printf("\n----- Edit Menu -----\n");
        printf("1. Edit Name\n");
        printf("2. Edit Number\n");
        printf("3. Edit Email\n");
        printf("4. Exit Editing\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter new name: ");
                scanf("%s", newValue);
                if (!name_valid(newValue)) {
                    printf("Invalid name! Only letters allowed.\n");
                    break; 
                }
                strcpy(addressBook->contacts[index].name, newValue);
                printf("Name updated successfully.\n");
                return;

            case 2:
                printf("Enter new number: ");
                scanf("%s", newValue);
                if (!moblie_number(newValue)) {
                    printf("Invalid number! Must be 10 digits.\n");
                    break;
                }
                if (!isUniquePhone(addressBook, newValue)) {
                    printf("Number already exists! Try another one.\n");
                    break;
                }
                strcpy(addressBook->contacts[index].phone, newValue);
                printf("Number updated successfully.\n");
                return;

            case 3:
                printf("Enter new email: ");
                scanf("%s", newValue);
                if (!email_valid(newValue)) {
                    printf("Invalid email format!\n");
                    break;
                }
                if (!isUniqueEmail(addressBook, newValue)) {
                    printf("Email already exists! Try another one.\n");
                    break;
                }
                strcpy(addressBook->contacts[index].email, newValue);
                printf("Email updated successfully.\n");
                return;

            case 4:
                printf("Returning to main menu...\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

        // Save after each successful edit
        saveContactsToFile(addressBook);

    } while (choice != 4);
}

void deleteContact(AddressBook *addressBook)
{
    char str[40];
    printf("Enter contact details to be deleted :\n");  /* Define the logic for deletecontact */
    scanf("%s", str);
    int index=findContact(addressBook,str);
    if(index==-1)
    {
        printf("Contact Not found\n");
        return;
    }
    for(int i=index; i<addressBook->contactCount-1;i++)
    {
        addressBook->contacts[i]=addressBook->contacts[i+1];
    }
    addressBook->contactCount--;
    saveContactsToFile(addressBook);
    printf("Contact Deleted Successfully\n");
}


int  name_valid(char *ch)
{
    int i;
    for(i=0;ch[i] != '\0'; i++)
    {
        if(!isalpha(ch[i]))
        {
            return 0;
        }
    }
    return 1;
}
int  moblie_number(char *number)
{
    int j;
    int length = strlen(number);
    if(length != 10) 
    {
        printf("Invalid Number,Enter 10 digits\n");
        return 0;
    }
    for(j=0; number[j] != '\0'; j++)
    {
        if(!isdigit(number[j]))
        {
            return 0;
        }
    }
    return 1;
    
}

int email_valid(char *email)
{

    int i;
    int at_flag = 1;
    int dot_flag = 1;

    for (i = 0; email[i] != '\0'; i++)
    {
        if (email[i] == '@')
            at_flag = 0;
        if (email[i] == '.')
            dot_flag = 0;
    }
    if (at_flag || dot_flag)
    {
        return 0;
    }
    char temp[100];
    strcpy(temp,email);
    char *token;
    int all_valid = 1;
    token = strtok(temp, "@.");
    while (token != NULL)
    {
        if (!(isalpha(token[0]) && islower(token[0])))
        {
            return 0;
        }
        token = strtok(NULL, "@.");
    }
    return 1;
}
int isUniquePhone(AddressBook *addressBook, char *phone)
{
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].phone, phone) == 0) {
            return 0; // duplicate found
        }
    }
    return 1; // unique
}

int isUniqueEmail(AddressBook *addressBook, char *email)
{
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].email, email) == 0) {
            return 0; // duplicate found
        }
    }
    return 1; // unique
}

