#include <stdio.h>
#include "contact.h"

int main() {
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do {
        printf("\n■=============================■\n");
           printf("\n%s    📝 Address Book Menu 📝\n %s", YELLOW, RESET);
        printf("\n■=============================■\n");
          printf("\n  1️⃣. Create contact:📂\n");
          printf("  2️⃣. Search contact:🔍\n");
          printf("  3️⃣. Edit contact:✍️\n");
          printf("  4️⃣. Delete contact:❌\n");
          printf("  5️⃣. List all contacts:📋\n");
          printf("  6️⃣. Save & Exit🔙\n");
        printf("\n■=============================■\n");
        printf(CYAN"Enter your choice: "RESET);
        if(scanf("%d", &choice)==1)
        {
            switch (choice) 
            {
                case 1:
                    createContact(&addressBook);
                    break;
                case 2:
                    searchContact(&addressBook);
                    break;
                case 3:
                    editContact(&addressBook);
                    break;
                case 4:
                    deleteContact(&addressBook);
                    break;
                case 5:
                    printf("Select sort criteria:\n");
                    printf("1. Sort by name\n");
                    printf("2. Sort by phone\n");
                    printf("3. Sort by email\n");
                    printf("Enter your choice: ");
                    int sortChoice;
                   if(scanf("%d", &sortChoice)==1)
                   {
                    listContacts(&addressBook, sortChoice);
                    break;
                   }
                   else
                  {
                    printf("ERROR: Invalid input. Try again.\n");
                    while(getchar() != '\n');
                  }
                case 6:
                    printf(YELLOW"Saving and Exiting...😍\n"RESET);
                    saveContactsToFile(&addressBook);
                    break;
                default:
                    printf("Invalid choice. Please try again.\n");
            }
        }
        else
        {
            printf("ERROR: Invalid input. Try again.\n");
            while(getchar() != '\n');
        }
    }
     while (choice != 6);
    
       return 0;
}
