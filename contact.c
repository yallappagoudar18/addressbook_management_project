#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<unistd.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"

void listContacts(AddressBook *addressBook) 
{
    // Sort contacts based on the chosen criteria
    for(int i = 0; i < addressBook->contactCount - 1; i++)
    {
        for(int j = 0; j < addressBook->contactCount - i - 1; j++)
        {
            if(strcasecmp(addressBook->contacts[j].name,
                          addressBook->contacts[j + 1].name) > 0)
            {
                Contact temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j + 1];
                addressBook->contacts[j + 1] = temp;
            }
        }
    }
    
    char temp[28];
    setbuffer(stdout,temp,1);      //for setting buffer size
    for(int i = 0; i <= 100; i++)
    {
    printf("[listing contact... %d%%]\r", i);
    usleep(10000);
    fflush(stdout);
    }
    printf("                      \r"); 
    printf("\n============================================================\n");
    printf("                    CONTACT LIST (SORTED)\n");
    printf("============================================================\n");

    printf("%-5s %-20s %-15s %-25s\n", "No.", "Name", "Phone", "Email");
    printf("------------------------------------------------------------\n");

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%-5d %-20s %-15s %-25s\n",
               i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }

    printf("============================================================\n\n");
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
     loadContactsFromFile(addressBook);

    // Load contacts from file during initialization (After files)
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

int validate_name(char *name)
{
     while(*name)
     {
        if((*name >= 'A' && *name <= 'Z') || (*name >= 'a' && *name <= 'z') || (*name == ' ') || (*name == '.'))
        {
            name++;
        } // valid
        else
        return 0;
     } 
    return 1; // notvalid.
}
int validate_mobile(char *mobile)
{
    int len = strlen(mobile);
        if(len != 10)
        {
            return 0;
        }
    while(*mobile)
     {
        
        if(*mobile >= '0' && *mobile <= '9')
        {
            mobile++;
        } // valid
        else
        return 0;
     } 
    return 1; 
}

int validate_mail(char *mail)
{
    int len = strlen(mail);

    int at_index = -1;
    if(!(*mail>='a' && *mail<='z'))
    {
         return 0;
    }
   
    for(int i = 0; i < len; i++)
    {
        if(mail[i] == '@')
        {
            at_index = i;
            break;
        }
    }

    if(at_index <= 0)
    {
        return 0;
    }

    if(len < 4 || strcmp(&mail[len - 4], ".com") != 0)
    {
        return 0;
    }

    int k = 0;
    while(k < at_index)
    {
        if((mail[k] >= 'a' && mail[k] <= 'z') || 
           (mail[k] >= '0' && mail[k] <= '9'))
        {
            k++;
        }
        else
        {
            return 0;
        }
    }

    return 1;
}
void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    
    char name[50];
    int valid;

    while(1)
    {
        printf("Enter the name : ");
        scanf(" %[^\n]", name);
        valid = validate_name(name);
        if(valid == 1)// valid
            break;
    }
    
    char mobile[11];
    
    while(1)
    {
        up:
        printf("Enter the mobile number : ");
        scanf(" %[^\n]", mobile);
        for(int i=0;i<addressBook->contactCount;i++)
        {
            if(strcmp(addressBook->contacts[i].phone,mobile)==0)
            {
                printf(RED "The number already exist, enter different number\n"RESET);
                goto up;
            }
        }
        valid = validate_mobile(mobile);
        if(valid == 1)
        {
            break;
        }
        
    }

    char mail[30];
    while(1)
    {
        again:
        printf("Enter the mail : ");
        scanf(" %[^\n]", mail);
        for(int i=0;i<addressBook->contactCount;i++)
        {
            if(strcmp(addressBook->contacts[i].email,mail)==0)
            {
                printf(RED"The mail already exist, enter different mail\n"RESET);
                goto again;
            }
        }
        valid = validate_mail(mail);
        if(valid == 1)
        {
            break;
        }
    }

     
    char temp[28];
    setbuffer(stdout,temp,1);      //for setting buffer size
    for(int i = 0; i <= 100; i++)
    {
    printf("[Creating contact... %d%%]\r", i);
    usleep(10000);
    fflush(stdout);
    }
    printf("                      \r"); 
    printf(GREEN"\ncontact created successfully\n"RESET);
    strcpy(addressBook->contacts[addressBook->contactCount].name,name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone,mobile);
    strcpy(addressBook->contacts[addressBook->contactCount].email,mail);
    addressBook->contactCount++;
}

int searchContact(AddressBook *addressBook, int mode)
{
    printf("1. Name\n2. Mobile\n3. Mail\n");

    int search;
    printf("\nEnter by which you want to search: ");
    scanf("%d", &search);

    char name[100], mobile[100], mail[100];
    int found[100];
    int count = 0;

    switch(search)
    {
        case 1:
        {
            printf("Enter name: ");
            scanf(" %[^\n]", name);

            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcasestr(addressBook->contacts[i].name, name) != NULL)
                {
                    printf("%-5d %-20s %-15s %-25s\n",
                           count + 1,
                           addressBook->contacts[i].name,
                           addressBook->contacts[i].phone,
                           addressBook->contacts[i].email);

                    found[count++] = i;
                }
            }

            if(count == 0)
            {
                printf(RED "Contact not found\n" RESET);
                return -1;
            }

            if(mode == 1)
            {
                return 0;
            }

            if(count == 1)
            {
                return found[0];
            }

            int choice;

            printf("Select contact (1-%d): ", count);
            scanf("%d", &choice);

            if(choice < 1 || choice > count)
            {
                printf(RED "Invalid selection\n" RESET);
                return -1;
            }

            return found[choice - 1];
        }

        case 2:
        {
            printf("Enter mobile: ");
            scanf(" %[^\n]", mobile);

            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].phone, mobile) == 0)
                {
                    printf("%-5d %-20s %-15s %-25s\n",
                           i + 1,
                           addressBook->contacts[i].name,
                           addressBook->contacts[i].phone,
                           addressBook->contacts[i].email);

                    return i;
                }
            }

            printf(RED "Contact not found\n" RESET);
            return -1;
        }

        case 3:
        {
            printf("Enter email: ");
            scanf(" %[^\n]", mail);

            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].email, mail) == 0)
                {
                    printf("%-5d %-20s %-15s %-25s\n",
                           i + 1,
                           addressBook->contacts[i].name,
                           addressBook->contacts[i].phone,
                           addressBook->contacts[i].email);

                    return i;
                }
            }

            printf(RED "Contact not found\n" RESET);
            return -1;
        }

        default:
            printf(RED "Invalid choice\n" RESET);
            return -1;
    }
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    index:
    int index = searchContact(addressBook,0);
    int ret;
    if(index == -1)
    {
        return;
    }
    int edit;
    
    //printf(" %-20s %-15s %-25s\n", addressBook->contacts[index].name,addressBook->contacts[index].phone, addressBook->contacts[index].email);
    printf("\nWhat do you want to edit?\n");
    printf("1. Name\n2. Phone\n3. Email\n");
    printf("Enter choice: ");
    scanf(" %d", &edit);

    int i = index;
   
    switch(edit)
    {
        case 1:
        edit1:
        char newname[100];
       
        printf("enter the new name : ");
        scanf(" %[^\n]",newname);
        ret=validate_name(newname);
        if(ret==0)
        {
            printf(RED"Invalid name!\n"RESET);
            goto edit1;
        }
        else
        {
            printf(GREEN"Edit successful!\n"RESET);
            strcpy(addressBook->contacts[i].name,newname);
        }
        break;

        case 2:
        char new[100];
        edit2:
        printf("enter the new mobile : ");
        scanf(" %[^\n]",new);
        for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].phone, new) == 0)
                {
                    printf(RED"number already exist!,enter alternate number.\n"RESET);
                    goto edit2;
                }
            }
        ret=validate_mobile(new);
        if(ret==0)
        {
            printf(RED"Invalid Number!\n"RESET);
            goto edit2;
        }
        else
        {
            printf(GREEN"Edit successful!\n"RESET);
            strcpy(addressBook->contacts[i].phone,new);
        }
        break;

        case 3:
        char gmail[100];
        edit3:
        printf("enter the new email : ");
        scanf(" %[^\n]",gmail);
        for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].email, gmail) == 0)
                {
                    printf(RED"gmail already exist!enter alternate number.\n"RESET);
                    goto edit3;
                }
            }
        ret= validate_mail(gmail);
       if(ret==0)
        {
            printf(RED"Invalid mail!\n"RESET);
            goto edit3;
        }
        else
        {
            printf(GREEN"Edit successful!\n"RESET);
            strcpy(addressBook->contacts[i].email,gmail);
        }
        break;

        default:
        printf(RED"Invalid choice\n"RESET);
        goto index;
    }   
    
    printf(GREEN"contact updated successfully.\n"RESET);
}

 void deleteContact(AddressBook *addressBook)
{
    int index = searchContact(addressBook,0);

    // If contact not found
    if(index == -1)
    {
        printf("Contact not found\n");
        return;
    }

    char ch;

    printf("\nSelected contact:\n");
    printf(" %-20s %-15s %-25s\n",
           addressBook->contacts[index].name,
           addressBook->contacts[index].phone,
           addressBook->contacts[index].email);

    printf("\nAre you sure you want to delete this contact? (y/n): ");
    scanf(" %c", &ch);

    if(ch == 'y' || ch == 'Y')
    {
        // Shift contacts left
        for(int i = index; i < addressBook->contactCount - 1; i++)
        {
            addressBook->contacts[i] = addressBook->contacts[i + 1];
        }

        addressBook->contactCount--;
    char temp[28];
    setbuffer(stdout,temp,1);      //for setting buffer size
    for(int i = 0; i <= 100; i++)
    {
    printf("[deleting contact... %d%%]\r", i);
    usleep(10000);
    fflush(stdout);
    }
    printf("                      \r"); 
        printf(GREEN"\nContact deleted successfully!\n"RESET);
    }
    else if(ch == 'n' || ch == 'N')
    {
        printf(GREEN"Deletion cancelled!\n"RESET);
    }
    else
    {
        printf(RED"Invalid choice\n"RESET);
    }
}