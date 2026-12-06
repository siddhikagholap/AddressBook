#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include <ctype.h>
//gcc main.c contact.c file.c -0 test
int validateName(char name[50])
{

    int i;

    if (strlen(name) < 4)
    {
        printf("Name must contain at least 4 characters\n");
        return 0;
    }

    for (i = 0; name[i] != '\0'; i++)
    {
        if (!isalpha(name[i]) && name[i] != ' ')
        {
            printf("Name must contain only alphabets\n");
            return 0;
        }
    }

    return 1;
}
int validatePhone(char phone[20])
{
    int i;
    
     if (phone[0] < '6' || phone[0] > '9')
    {
        printf("First digit must be between 6 and 9\n");
        return 0;
    }

    if (strlen(phone) != 10)
    {
        printf("Phone number must contain exactly 10 digits\n");
        return 0;
    }

    for (i = 0; phone[i] != '\0'; i++)
    {
        if (!isdigit(phone[i]))
        {
            printf("Phone number must contain only digits\n");
            return 0;
        }
    }

    return 1;
}

int unique_no(AddressBook *addressBook, char phone[])
{
    int i;

    for (i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].phone, phone) == 0)
        {
            printf("Phone number already exists\n");
            return 0;  
        }
    }

    return 1;  
}

int validateEmail(char email[50])
{
    int i, atpos = -1;
    int atcount = 0;
    int dotcount = 0;
    int dotpos = -1;

    // First character must be an alphabet
    if (!isalpha((unsigned char)email[0]))
    {
        printf("Email must start with an alphabet\n");
        return 0;
    }

    for (i = 0; email[i] != '\0'; i++)
    {
        if (email[i] == '@')
        {
            atcount++;
            atpos = i;
        }

        if (email[i] == '.')
        {
            dotcount++;
            dotpos = i;
        }

        if (!isalnum((unsigned char)email[i]) &&
            email[i] != '@' && email[i] != '.' &&
            email[i] != '_' && email[i] != '-')
        {
            printf("Invalid character in email\n");
            return 0;
        }
    }

    if (atcount != 1)
    {
        printf("Email must contain exactly one @\n");
        return 0;
    }

    if (atpos == 0)
    {
        printf("Email cannot start with @\n");
        return 0;
    }

    if (dotcount == 0 || dotpos < atpos)
    {
        printf("A dot must appear after @\n");
        return 0;
    }

    if (dotpos == atpos + 1 || dotpos == (int)strlen(email) - 1)
    {
        printf("Characters are required before and after the dot\n");
        return 0;
    }

    if (email[atpos + 1] == '.' || email[atpos - 1] == '.')
    {
        printf("Invalid position of dot\n");
        return 0;
    }

    return 1;
}
int unique_email(AddressBook *addressBook, char email[])
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].email, email) == 0)
        {
            return 0;
        }
    }

    return 1;
}

void listContacts(AddressBook *addressBook) 
{
    // Sort contacts based on the chosen criteria
    int i;
    if(addressBook->contactCount==0)
    {
        printf("No contact found\n");
        return;
    }
    for(i=0;i<addressBook->contactCount;i++)
    {
        printf("contact %d\n",i+1);
        printf("Name:%s\n",addressBook->contacts[i].name);
        printf("Phone no.:%s\n",addressBook->contacts[i].phone);
        printf("Email:%s\n",addressBook->contacts[i].email);
        printf("--------------------------------------\n");
    }
    
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    loadContactsFromFile(addressBook);
    
    

}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    int i=addressBook->contactCount;
    if(addressBook->contactCount>=MAX_CONTACTS)
    {
        printf("Address book is full\n");
        return;
    }
    int valid=0;
    int attempt;
for(attempt=0;attempt<3;attempt++)
{
    printf("Enter name: ");
    if(scanf(" %49[^\n]", addressBook->contacts[i].name)!=1)
    {
        printf("\nFailed to read name");
        return;
    }
    if(validateName(addressBook->contacts[i].name))
    {
        valid=1;
        break;
    }
}
if(valid==0)
{
    printf("\nMaximum attempt reached failed to enter valid name");
    return;
}
int ch;
while((ch=getchar())!='\n' && ch!=EOF)
{
    ;
}
int len;
int valid_p=0;
 char *phone = addressBook->contacts[i].phone;
   for(attempt=0;attempt<3;attempt++)
   {
    valid_p=0;
    printf("Enter phone no:\n");
    
    if(scanf(" %19[^\n]",phone)!=1)
    {
        printf("\nFailed to read number");
        return;
    }
    int ch;
while ((ch = getchar()) != '\n' && ch != EOF)
{
    ;
}
   len = strlen(phone);
   
        if (phone[0] < '6' || phone[0] > '9')
        {
            printf("First digit must be between 6 and 9\n");
            continue;
        }
        
        

        if (len != 10)
        {
            printf("Phone number must contain exactly 10 digits\n");
            continue;
        }
        
    valid_p=1;
           
            for (int j = 0; j < len; j++)
            {
                if (!isdigit((unsigned char)phone[j]))
                {
                    printf("Phone number must contain only digits\n");
                    valid_p = 0;
                    break;
                }
            }
            if (valid_p == 1)
{
    if (unique_no(addressBook, phone) == 0)
    {
        printf("Phone number already exists. Enter a different number.\n");
        valid_p = 0;
        continue;
    }

    break;
}
    

   }
   if(valid_p==0)
   {
    printf("\nMaximum attempt reached");
    return;
   }

int email_valid = 0;

for (attempt = 0; attempt < 3; attempt++)
{
    printf("Enter email: ");

    if (scanf(" %49s", addressBook->contacts[i].email) != 1)
    {
        printf("Failed to read email\n");
        return;
    }

    if (validateEmail(addressBook->contacts[i].email))
    {
        if (unique_email(addressBook,
                         addressBook->contacts[i].email) == 0)
        {
            printf("Email already exists. Enter another email.\n");
            continue;
        }

        email_valid = 1;
        break;
    }

}

if (email_valid == 0)
{
    printf("Maximum 3 attempts reached. Contact not created.\n");
    return;
}
addressBook->contactCount++;

printf("Contact added successfully!!\n");
}



void searchContact(AddressBook *addressBook)
{
    char search[50];
    int i, flag = 0;
    int choice;

    if (addressBook->contactCount == 0)
    {
        printf("No contact found\n");
        return;
    }

    printf("Search contact by:\n");
    printf("1. Name\n");
    printf("2. Phone no.\n");
    printf("3. Email\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");

    if (scanf("%d", &choice) != 1)
    {
        printf("Invalid input\n");
        return;
    }

    switch (choice)
    {
        case 1:
            printf("Enter name to search: ");
            scanf(" %49[^\n]", search);
            break;

        case 2:
            printf("Enter phone no. to search: ");
            scanf(" %49s", search);
            break;

        case 3:
            printf("Enter email to search: ");
            scanf(" %49s", search);
            break;

        case 4:
            return;

        default:
            printf("Invalid input\n");
            return;
    }

    for (i = 0; i < addressBook->contactCount; i++)
    {
        if ((choice == 1 &&
             strcmp(addressBook->contacts[i].name, search) == 0) ||
            (choice == 2 &&
             strcmp(addressBook->contacts[i].phone, search) == 0) ||
            (choice == 3 &&
             strcmp(addressBook->contacts[i].email, search) == 0))
        {
            flag = 1;

            printf("--- Contact found ---\n");
            printf("Name: %s\n", addressBook->contacts[i].name);
            printf("Phone no.: %s\n", addressBook->contacts[i].phone);
            printf("Email: %s\n", addressBook->contacts[i].email);
        }
    }

    if (flag == 0)
    {
        printf("Contact not found\n");
    }
}


void editContact(AddressBook *addressBook)
{
    char editcontacts[50];
    int i;

    if (addressBook->contactCount == 0)
    {
        printf("No contact found\n");
        return;
    }

    printf("Enter the name for edit:\n");
    scanf(" %49[^\n]", editcontacts);

    printf("Searching for: [%s]\n", editcontacts);

    for (i = 0; i < addressBook->contactCount; i++)
    {
        
        if (strcmp(addressBook->contacts[i].name, editcontacts) == 0)
        {
            printf("--- Contact found ---\n");
            printf("Name: %s\n", addressBook->contacts[i].name);
            printf("Phone no.: %s\n", addressBook->contacts[i].phone);
            printf("Email: %s\n", addressBook->contacts[i].email);

            char new[50];
            int choice;

            printf("------- Select for Edit -------\n");
            printf("1. Name\n");
            printf("2. Phone no.\n");
            printf("3. Email\n");
            printf("4. Exit\n");
            printf("Enter your choice: ");

            if (scanf("%d", &choice) != 1)
            {
                printf("Invalid choice\n");
                return;
            }

            switch (choice)
            {
                case 1:
                    printf("Enter new name:\n");
                    scanf(" %49[^\n]", new);

                    while (validateName(new) == 0)
                    {
                        printf("Name must contain only alphabets and spaces\n");
                        printf("Enter new name again:\n");
                        scanf(" %49[^\n]", new);
                    }

                    printf("Updating index: %d\n", i);
                    printf("Old name: %s\n",
                           addressBook->contacts[i].name);
                    printf("New name: %s\n", new);

                    strcpy(addressBook->contacts[i].name, new);
                    printf("New name updated successfully!\n");
                    break;

                case 2:
                    printf("Enter new phone number:\n");
                    scanf(" %49s", new);

                    while (validatePhone(new) == 0)
                    {
                        printf("Invalid phone number\n");
                        printf("Enter new phone number again:\n");
                        scanf(" %49s", new);
                    }

                    strcpy(addressBook->contacts[i].phone, new);
                    printf("New phone number updated successfully!\n");
                    break;

                case 3:
                    printf("Enter new email:\n");
                    scanf(" %49s", new);

                    while (validateEmail(new) == 0)
                    {
                        printf("Invalid email\n");
                        printf("Enter new email again:\n");
                        scanf(" %49s", new);
                    }

                    strcpy(addressBook->contacts[i].email, new);
                    printf("Email updated successfully!\n");
                    break;

                case 4:
                    printf("Edit cancelled\n");
                    return;

                default:
                    printf("Invalid choice\n");
                    return;
            }
 saveContactsToFile(addressBook);
            return;
        }
    }

    printf("Contact not found\n");
}






















void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
   char search[50];
    int i, j, choice, count, selected;
    int matches[MAX_CONTACTS];

    if (addressBook->contactCount == 0)
    {
        printf("No contacts available to delete\n");
        return;
    }

    while (1)
    {
        printf("\n--- Delete Contact ---\n");
        printf("1. Delete by Name\n");
        printf("2. Delete by Phone Number\n");
        printf("3. Delete by Email\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input\n");
            while (getchar() != '\n')
                ;
            return;
        }

        if (choice == 4)
            return;

        if (choice < 1 || choice > 4)
        {
            printf("Invalid choice\n");
            continue;
        }

        if (choice == 1)
        {
            printf("Enter name: ");
            scanf(" %49[^\n]", search);
        }
        else if (choice == 2)
        {
            printf("Enter phone number: ");
            scanf("%49s", search);
        }
        else
        {
            printf("Enter email: ");
            scanf("%49s", search);
        }

        count = 0;

        for (i = 0; i < addressBook->contactCount; i++)
        {
            if ((choice == 1 &&
                 strcmp(addressBook->contacts[i].name, search) == 0) ||
                (choice == 2 &&
                 strcmp(addressBook->contacts[i].phone, search) == 0) ||
                (choice == 3 &&
                 strcmp(addressBook->contacts[i].email, search) == 0))
            {
                matches[count] = i;
                count++;
            }
        }

        if (count == 0)
        {
            printf("Contact not found\n");
            continue;
        }

        printf("\n--- Matching Contacts ---\n");

        for (i = 0; i < count; i++)
        {
            int index = matches[i];

            printf("\n%d. Name: %s\n", i + 1,
                   addressBook->contacts[index].name);
            printf("   Phone: %s\n",
                   addressBook->contacts[index].phone);
            printf("   Email: %s\n",
                   addressBook->contacts[index].email);
        }

        printf("\nEnter contact number to delete (0 to cancel): ");

        if (scanf("%d", &selected) != 1)
        {
            printf("Invalid input\n");
            while (getchar() != '\n')
                ;
            return;
        }

        if (selected == 0)
        {
            printf("Deletion cancelled\n");
            continue;
        }

        if (selected < 1 || selected > count)
        {
            printf("Invalid selection\n");
            continue;
        }

        selected = matches[selected - 1];

        printf("\nAre you sure you want to delete this contact?\n");
        printf("1. Yes\n");
        printf("2. No\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input\n");
            while (getchar() != '\n')
                ;
            return;
        }

        if (choice != 1)
        {
            printf("Deletion cancelled\n");
            continue;
        }

        for (j = selected; j < addressBook->contactCount - 1; j++)
        {
            addressBook->contacts[j] =
                addressBook->contacts[j + 1];
        }

        addressBook->contactCount--;

        printf("Contact deleted successfully!\n");
    }
}
