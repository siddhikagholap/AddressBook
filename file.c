#include <stdio.h>
#include "file.h"

// void saveContactsToFile(AddressBook *addressBook) 
// {
//     FILE *fp = fopen("contacts.txt", "w");
//     int i;

//     if (fp == NULL)
//     {
//         printf("Error opening file for saving\n");
//         return;
//     }

//     for (i = 0; i < addressBook->contactCount; i++)
//     {
//         fprintf(fp, "%s|%s|%s\n",
//                 addressBook->contacts[i].name,
//                 addressBook->contacts[i].phone,
//                 addressBook->contacts[i].email);
//     }

//     fclose(fp);
//     printf("Contacts saved successfully!\n");
// }


void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fp = fopen("contact.csv", "w");
    int i;

    if (fp == NULL)
    {
        perror("Error opening contacts.txt");
        return;
    }
    fprintf(fp,"#%d\n",addressBook->contactCount);

    printf("Saving to: contact.csv\n");
    printf("Total contacts: %d\n", addressBook->contactCount);

    for (i = 0; i < addressBook->contactCount; i++)
    {
        printf("Saving [%d]: %s | %s | %s\n",
               i,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);

        fprintf(fp, "%s|%s|%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    if (fclose(fp) == EOF)
    {
        perror("Error closing contacts.txt");
        return;
    }

    printf("Contacts saved successfully!\n");
}

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fp = fopen("contact.csv", "r");

    if (fp == NULL)
    {
        addressBook->contactCount = 0;
        return;
    }

    addressBook->contactCount = 0;

    
while (addressBook->contactCount < MAX_CONTACTS &&
       fscanf(fp, " %49[^|]|%19[^|]|%49[^\n]",
              addressBook->contacts[addressBook->contactCount].name,
              addressBook->contacts[addressBook->contactCount].phone,
              addressBook->contacts[addressBook->contactCount].email) == 3)
{
    addressBook->contactCount++;
}

fclose(fp);
}
