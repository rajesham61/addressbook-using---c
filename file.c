#include <stdio.h>
#include<string.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook)
{
     FILE *fp = fopen("contacts.csv", "w");
    if (fp == NULL)
    {
        printf("Error saving contacts!\n");
        return;
    }

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    fclose(fp);
    printf("Contacts saved successfully to file.\n");
}

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fp = fopen("contacts.csv", "r");
    if (fp == NULL)
    {
        printf("No saved contacts found.\n");
        addressBook->contactCount = 0;
        return;
    }

    addressBook->contactCount = 0;
    char line[200];

    while (fgets(line, sizeof(line), fp))
    {
        line[strcspn(line, "\n")] = '\0';  // remove newline

        // Split line by commas
        char *name = strtok(line, ",");
        char *phone = strtok(NULL, ",");
        char *email = strtok(NULL, ",");

        if (name && phone && email)
        {
            strcpy(addressBook->contacts[addressBook->contactCount].name, name);
            strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);
            strcpy(addressBook->contacts[addressBook->contactCount].email, email);
            addressBook->contactCount++;
        }

        if (addressBook->contactCount >= MAX_CONTACTS)
        {
            printf("Warning: Maximum contacts loaded (%d)\n", MAX_CONTACTS);
            break;
        }
    }

    fclose(fp);
    printf("Contacts loaded successfully (%d contacts).\n", addressBook->contactCount);
}
