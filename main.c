// This project is a Contact Management System in C
// It allows users to add, search, edit, delete, and list contacts
// Uses file handling for persistent storage and validation
#include <stdio.h>
#include<stdlib.h>
#include "contact.h"
#include<stdio_ext.h>
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"

int main() 
{
    char choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    addressBook.contactCount;


    do 
    {
        printf("\n--------------------------------\n");
        printf("|      Address Book Menu:      |\n");
        printf("--------------------------------\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
    	printf("6. Save and Exit\n");		
        //printf("7. Exit\n");
        printf("---------------------------------\n");
        __fpurge(stdin);
        printf("Enter your choice: ");
        scanf(" %c", &choice);
        
        
        switch (choice) 
        {
            case '1':
                createContact(&addressBook);
                break;
            case '2':
                searchContact(&addressBook,1);
                break;
            case '3':
                editContact(&addressBook);
                break;
            case '4':
                deleteContact(&addressBook);
                break;
            case '5':          
                listContacts(&addressBook);
                break;
            case '6':
                printf(GREEN"\nSaving and Exiting...\n"RESET);
                saveContactsToFile(&addressBook);
                break;
            default:
                printf(RED"Invalid choice. Please try again.\n"RESET);
        }
    } while (choice != '6');
    
    return 0;
}
