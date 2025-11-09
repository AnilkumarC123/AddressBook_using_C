    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <ctype.h>
    #include "contact.h"
    #include "file.h"
    #include "populate.h"

    // Forward declarations
    int search_by_name(AddressBook *addressBook, char *name);
    int search_by_phone(AddressBook *addressBook, char *phone);
    int search_by_mail(AddressBook *addressBook, char *mail);

    /* -------------------- SORT & DISPLAY -------------------- */
    void listContacts(AddressBook *addressBook, int sortCriteria)
    {
        if (addressBook->contactCount == 0)
        {
            printf("No contacts to display.\n");
            return;
        }

        int i, j;
        Contact temp;

        // Sort by name
        if (sortCriteria == 1)
        {
            for (i = 0; i < addressBook->contactCount - 1; i++)
            {
                for (j = 0; j < addressBook->contactCount - i - 1; j++)
                {
                    if (strcasecmp(addressBook->contacts[j].name, addressBook->contacts[j + 1].name) > 0)
                    {
                        temp = addressBook->contacts[j];
                        addressBook->contacts[j] = addressBook->contacts[j + 1];
                        addressBook->contacts[j + 1] = temp;
                    }
                }
            }
        }
        // Sort by phone
        else if (sortCriteria == 2)
        {
            for (i = 0; i < addressBook->contactCount - 1; i++)
            {
                for (j = 0; j < addressBook->contactCount - i - 1; j++)
                {
                    if (strcasecmp(addressBook->contacts[j].phone, addressBook->contacts[j + 1].phone) > 0)
                    {
                        temp = addressBook->contacts[j];
                        addressBook->contacts[j] = addressBook->contacts[j + 1];
                        addressBook->contacts[j + 1] = temp;
                    }
                }
            }
        }
        // Sort by email
        else if (sortCriteria == 3)
        {
            for (i = 0; i < addressBook->contactCount - 1; i++)
            {
                for (j = 0; j < addressBook->contactCount - i - 1; j++)
                {
                    if (strcasecmp(addressBook->contacts[j].email, addressBook->contacts[j + 1].email) > 0)
                    {
                        temp = addressBook->contacts[j];
                        addressBook->contacts[j] = addressBook->contacts[j + 1];
                        addressBook->contacts[j + 1] = temp;
                    }
                }
            }
        }
        printf("\n■======================================================================■");
        printf("\n|                        %s📒 CONTACT LIST%s                               |", BLUE, RESET);
        printf("\n■======================================================================■");
        printf("\n| %s%-4s%s | %s%-20s%s | %s%-15s%s | %s%-20s%s |",RED, "No.", RESET,RED, "NAME", RESET,RED, "PHONE", RESET,RED, "EMAIL", RESET);

        printf("\n|------|----------------------|-----------------|----------------------|");
        for (i = 0; i < addressBook->contactCount; i++)
        {
            printf("\n| %-4d | %-20s | %-15s | %-20s |",i + 1, addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        }
        printf("\n■======================================================================■\n");
    }

    /* -------------------- INITIALIZATION -------------------- */
    void initialize(AddressBook *addressBook)
    {
        addressBook->contactCount = 0;
        loadContactsFromFile(addressBook);
    }

    void saveAndExit(AddressBook *addressBook)
    {
        saveContactsToFile(addressBook);
        printf("Contacts saved successfully. Exiting...\n");
        exit(EXIT_SUCCESS);
    }

    /* -------------------- VALIDATIONS -------------------- */
    int validate_name(AddressBook *addressBook, char *name)
    {
        if (!isalpha(name[0]))
        {
            printf(RED"Invalid name: should start with an alphabet.\n"RESET);
            return 1;
        }

        for (int i = 0; name[i]; i++)
        {
            if (!isalpha(name[i]) && name[i] != ' ' && name[i] != '.')
            {
                printf("Invalid character '%c' in name.\n", name[i]);
                return 1;
            }
        }
        return 0;
    }

    int validate_number(AddressBook *addressBook, char *number)
    {
        if (strlen(number) != 10)
            return 1;

        for (int i = 0; i < 10; i++)
        {
            if (!isdigit(number[i]))
                return 1;
        }
        for(int i=0;i<addressBook->contactCount;i++)
        {
            if(strcmp(addressBook->contacts[i].phone, number)==0)
            {
                printf(RED"We found same phone number..."RESET);
                return 1;
            }
        }
        return 0;
    }

    int validate_mail(AddressBook *addressBook, char *mail)
    {
        int len = strlen(mail);
        int at_count = 0;
        int at_index = -1;
        int com_count = 0;

        if (!isalpha(mail[0]))
        {
            printf(RED "Invalid email: First character must be an alphabet.\n" RESET);
            return 1;
        }

        for (int i = 0; i < len; i++)
        {
            if (mail[i] == '@')
            {
                at_count++;
                at_index = i;
            }
        }

        if (at_count != 1)
        {
            printf(RED "Invalid email: Must contain exactly one '@'.\n" RESET);
            return 1;
        }

        if (at_index == 0 || at_index >= len - 5)
        {
            printf(RED "Invalid email: '@' is in the wrong position.\n" RESET);
            return 1;
        }

        char *ptr = mail;
        while ((ptr = strstr(ptr, ".com")) != NULL)
        {
            com_count++;
            ptr += 4; 
        }

        if (com_count != 1)
        {
            printf(RED "Invalid email: Must contain exactly one '.com'.\n" RESET);
            return 1;
        }

        if (strcmp(mail + len - 4, ".com") != 0)
        {
            printf(RED "Invalid email: Must end with '.com'.\n" RESET);
            return 1;
        }
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].email, mail) == 0)
            {
                printf(RED "Duplicate email found in address book.\n" RESET);
                return 1;
            }
        }

        return 0; 
    }


    /* -------------------- CREATE CONTACT -------------------- */
    void createContact(AddressBook *addressBook)
    {
        if (addressBook->contactCount >= MAX_CONTACTS)
        {
            printf("Address book full!\n");
            return;
        }

        char name[50], number[15], mail[50];
        int valid;

        do
        {
            printf("Enter name: ");
            scanf(" %[^\n]", name);
            valid = validate_name(addressBook, name);
        } while (valid);

        do
        {
            printf("Enter phone number: ");
            scanf(" %[^\n]", number);
            valid = validate_number(addressBook, number);
            if (valid)
                printf(RED"Invalid number. Try again.\n"RESET);
        } while (valid);

        do
        {
            printf("Enter email : ");
            scanf(" %[^\n]", mail);
            valid = validate_mail(addressBook, mail);
            if (valid)
                printf(RED"Invalid email. Try again.\n"RESET);
        } while (valid);

        strcpy(addressBook->contacts[addressBook->contactCount].name, name);
        strcpy(addressBook->contacts[addressBook->contactCount].phone, number);
        strcpy(addressBook->contacts[addressBook->contactCount].email, mail);

        addressBook->contactCount++;
        printf(BLUE"✅ Contact added successfully!\n"RESET);
    }

    /* -------------------- SEARCH FUNCTIONS -------------------- */
    int search_by_name(AddressBook *addressBook, char *name)
    {
        int matches[100], count = 0;
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcasestr(addressBook->contacts[i].name, name))
            {
                printf("%d. Name: %s | Phone: %s | Email: %s\n",
                    i + 1, addressBook->contacts[i].name,
                    addressBook->contacts[i].phone,
                    addressBook->contacts[i].email);
                matches[count++] = i;
            }
        }

        if (count == 0)
        {
            printf(RED"No contact found with name '%s'\n"RESET, name);
            return -1;
        }

        if (count == 1)
            return matches[0];

        int choice;
        printf("Multiple contacts found. Choose one (1-%d): ", count);
        scanf("%d", &choice);
        if (choice >= 1 && choice <= count)
        {
            printf(" Name: %s | Phone: %s | Email: %s\n",addressBook->contacts[matches[choice-1]].name,addressBook->contacts[matches[choice-1]].phone,addressBook->contacts[matches[choice-1]].email);
            return matches[choice - 1];
        }

        printf("Invalid choice.\n");
        return -1;
    }

    int search_by_phone(AddressBook *addressBook, char *phone)
    {
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].phone, phone) == 0)
            {
                printf("Contact found: %s | %s | %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                return i;
            }
        }
        printf(RED"No contact found with phone: %s\n"RESET, phone);
        return -1;
    }

    int search_by_mail(AddressBook *addressBook, char *mail)
    {
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcasecmp(addressBook->contacts[i].email, mail) == 0)
            {
                printf("Contact found: %s | %s | %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                return i;
            }
        }
        printf(RED"No contact found with email: %s\n"RESET, mail);
        return -1;
    }

    /* -------------------- SEARCH MENU -------------------- */
    void searchContact(AddressBook *addressBook)
    {
        int choice;
        char input[50];

        printf(GREEN"\nSearch Options:\n"RESET);
        printf("1. By name\n2. By mobile number\n3. By email ID\n4. Exit\n");
        printf("Enter choice: ");
        if(scanf("%d", &choice)==1)
    {
        switch (choice)
        {
        case 1:
            printf("Enter name to search: ");
            scanf(" %[^\n]", input);
            search_by_name(addressBook, input);
            break;
        case 2:
            printf("Enter mobile number to search: ");
            scanf(" %[^\n]", input);
            search_by_phone(addressBook, input);
            break;
        case 3:
            printf("Enter email ID to search: ");
            scanf(" %[^\n]", input);
            search_by_mail(addressBook, input);
            break;
        default:
            printf("...INVALID...\n");
            break;
        }
    }

        else
        {
        printf(RED"ERROR: Invalid input. Try again.\n"RESET);
        while(getchar() != '\n');
        }
    }
    void choise_based_edit(AddressBook *addressBook, int i)
    {
        int choice;
        char name_edit[50];
        char number_edit[15];
        char mail_edit[50];

        printf("\n %sWhat would you like to edit❔%s\n", RED, RESET);
        printf("1. Name\n2. Phone Number\n3. Email ID\n4. Exit\n");
        printf("Enter your choice: ");
        if(scanf("%d", &choice)==1)
    {
        switch (choice)
        {
            case 1:
                printf("Enter new name: ");
                scanf(" %[^\n]", name_edit);
                strcpy(addressBook->contacts[i].name, name_edit);
                printf("%sName updated successfully 😍 %s\n", BLUE, RESET);
                break;

            case 2:
                printf("Enter new phone number: ");
                scanf(" %[^\n]", number_edit);
                strcpy(addressBook->contacts[i].phone, number_edit);
                printf("%sPhone number updated successfully 😍 %s\n", BLUE, RESET);
                break;

            case 3:
                printf("Enter new email ID: ");
                scanf(" %[^\n]", mail_edit);
                strcpy(addressBook->contacts[i].email, mail_edit);
                printf("%sEmail updated successfully 😍 %s\n", BLUE, RESET);
                break;

            case 4:
                printf("Exiting edit menu.\n");
                return;

            default:
                printf("Invalid choice.\n");
                return;
        }
    }
        else
        {
        printf(RED"ERROR: Invalid input. Try again.\n"RESET);
        while(getchar() != '\n');
        }
        

        printf("Updated Contact: %s | %s | %s\n",
            addressBook->contacts[i].name,
            addressBook->contacts[i].phone,
            addressBook->contacts[i].email);
    }

    void editContact(AddressBook *addressBook)
    {
        int option;
        printf(GREEN"\nEdit Contact\n"RESET);
        printf("1. By name\n2. By mobile number\n3. By email ID\n4. Exit\n");
        printf("Enter option: ");
        if(scanf("%d", &option)==1)
        {
            switch (option)
            {
                case 1:
                {
                    char name[50];
                    printf("Enter name: ");
                    scanf(" %[^\n]", name);
                    int i = search_by_name(addressBook, name);
                    if (i == -1)
                        printf(MAGENTA"Contact not found. Cannot edit.\n"RESET);
                    else
                        choise_based_edit(addressBook, i);
                    break;
                }

                case 2:
                {
                    char number[15];
                    printf("Enter number: ");
                    scanf(" %[^\n]", number);
                    int i = search_by_phone(addressBook, number);
                    if (i == -1)
                        printf(YELLOW"Contact not found. Cannot edit.\n"RESET);
                    else
                        choise_based_edit(addressBook, i);
                    break;
                }

                case 3:
                {
                    char mail[50];
                    printf("Enter Email ID: ");
                    scanf(" %[^\n]", mail);
                    int i = search_by_mail(addressBook, mail);
                    if (i == -1)
                        printf(YELLOW"Contact not found. Cannot edit.\n"RESET);
                    else
                        choise_based_edit(addressBook, i);
                    break;
                }

                case 4:
                    printf(BLUE"Exiting edit menu.\n"RESET);
                    break;

                default:
                    printf(RED"Invalid option.\n"RESET);
                    break;
            }
        }
        else
        {
        printf(RED"ERROR: Invalid input. Try again.\n"RESET);
        while(getchar() != '\n');
        }

    }


    void deleteContact(AddressBook *addressBook)

    {
        int choice;
        printf(GREEN"\nDelete Contact\n"RESET);
        printf("1. By Name\n2. By Phone Number\n3. By Email ID\n4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) == 1)
        {
            int i = -1;

            switch (choice)
            {
                case 1:
                {
                    char name[50];
                    printf("Enter name: ");
                    scanf(" %[^\n]", name);
                    i = search_by_name(addressBook, name);
                    break;
                }

                case 2:
                {
                    char number[15];
                    printf("Enter phone number: ");
                    scanf(" %[^\n]", number);
                    i = search_by_phone(addressBook, number);
                    break;
                }

                case 3:
                {
                    char mail[50];
                    printf("Enter email ID: ");
                    scanf(" %[^\n]", mail);
                    i = search_by_mail(addressBook, mail);
                    break;
                }

                case 4:
                    printf("Exiting delete menu.\n");
                    return;

                default:
                    printf("Invalid option.\n");
                    return;
            }

            if (i == -1)
            {
                printf(MAGENTA"Contact not found. Cannot delete.\n"RESET);
                return;
            }

            // Confirm before deleting
            char confirm;
            printf("  %sAre you sure you want to delete this contact? (y/n): %s", RED, RESET);
            scanf(" %c", &confirm);

            if (confirm == 'y' || confirm == 'Y')
            {
                // Shift all contacts one step left from index i
                for (int j = i; j < addressBook->contactCount - 1; j++)
                {
                    addressBook->contacts[j] = addressBook->contacts[j + 1];
                }

                addressBook->contactCount--;

                printf("%s Contact deleted successfully! %s\n", BLUE, RESET);
            }
            else
            {
                printf("Deletion cancelled.\n");
            }
        }
        else
        {
            printf(RED"ERROR: Invalid input. Try again.\n"RESET);
            while (getchar() != '\n');
        }
    }


