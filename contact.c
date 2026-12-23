#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
void listContacts(AddressBook *addressBook) 
{
    int option;
    printf(MAGENTA "How you want to sort the contacts:\n\n" RESET);
    printf(GREEN "Enter the option:\n1.By Name\n2.By Phone Number\n3.By Email id\n4.Exit\n\n" RESET);
    scanf("%d",&option);
    if(option<1 || option>4){
        printf(RED "Invalid option entered!!" RESET);
        return;
    }
    printf("\n");
    printf(BLUE "Total number of Contacts:%d\n\n" RESET,addressBook->contactCount);
    printf(MAGENTA "Serial No.\tName\t\t\t Phone number\t  Email Id\n" RESET);
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        for(int j = 0; j < addressBook->contactCount - i - 1; j++)
        {
            int res;
    switch(option)
    {
        case 1: {
                res=strcmp(addressBook->contacts[j].name, addressBook->contacts[j + 1].name);
                break;
                }
        case 2: {
                res=strcmp(addressBook->contacts[j].phone, addressBook->contacts[j + 1].phone);
                break;
                }
        case 3: {
                res=strcmp(addressBook->contacts[j].email, addressBook->contacts[j + 1].email);
                break;
                }
        case 4: return;
    }
    if(res>0)
    {
        Contact temp = addressBook->contacts[j];
        addressBook->contacts[j] = addressBook->contacts[j + 1];
        addressBook->contacts[j + 1] = temp;
    }
                   
    }
}
   for(int i=0; i <addressBook->contactCount; i++)
    {
       printf(CYAN "%-15d %-25s %-15s %-40s\n" RESET, i+1, addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
}
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0; 
    loadContactsFromFile(addressBook);
}
void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); 
    exit(EXIT_SUCCESS); 
}

int validate_name(char *name)
{
    int i=0;
    while(name[i])
        {
            if((name[i]>='A' && name[i]<='Z') || (name[i]>='a' && name[i]<='z') || name[i]=='.' || name[i]==' ')
            {
                i++;
            }
            else
            {
                printf(RED "Please Enter the valid name!\n\n" RESET);
                return 0;
            }
       }
    return 1;
}

int check_phone(char *,AddressBook*);
int check_email(char *,AddressBook*);

int validate_num(char phone[],AddressBook *addressBook){
    int i=0;
    if(strlen(phone)!=10){
        printf(RED "Please Enter 10 digit number!, Please enter again\n\n" RESET);
        return 0;
    }
    while(phone[i]){
        if(phone[i]>='0' && phone[i]<='9'){
            i++;
        }
        else{
            printf(RED "Please Enter only the numbers!\n\n" RESET);
            return 0;
        }
    }
    if(check_phone(phone,addressBook)==1){
        printf(RED "Entered Number is already exist in the Contact List!, Please enter again\n\n" RESET);
        return 0;
    }
    return 1;
}
int check_phone(char phonenum[],AddressBook *addressBook){
    int i=0;
    while(i<addressBook->contactCount){
         if(strcmp(phonenum,addressBook->contacts[i].phone)==0){
            return 1;
         }
         i++;
    }
    return 0;
}


int validate_email(char email[],AddressBook *addressBook){
    int i=0;
    int len=strlen(email);
    if(email[i]=='@' || (email[i]>='0'&& email[i]<='9')){
        printf(RED "Email can't start from the digits or @ symbol!,Please enter again\n\n" RESET);
        return 0;
    }
    if(email[len-4]!='.' || email[len-3]!='c' || email[len-2]!='o' ||email[len-1]!='m'){
        printf(RED "Email id should end with .com onlyyy!, Please enter again\n\n" RESET);
        return 0;
    }
    int count=0;
    while(i<len-4){
        if(email[i]=='@'){
            count++;
        }
        if(!((email[i]>='a' && email[i]<='z') || email[i]>='0' && email[i]<='9' || email[i]=='@' || email[i]=='.')){
            printf(RED "Can't use specail characters in email id!, Please enter again\n\n" RESET);
           return 0;
        }
        if(email[i]=='@' && email[i+1]=='.'){
            printf(RED "Invalid email: '@' cannot be followed by '.'\n\n" RESET);
            return 0;
        }
        i++;
    }
    if(count!=1){
        printf(RED "Please Enter a valid email with one '@' symbol!, please enter again\n\n" RESET);
        return 0;
    }
    if(check_email(email,addressBook)==1){
        printf(RED "Entered email id is already exist in the Contact List!, please enter again\n\n" RESET);
        return 0;
    }
    return 1;
}
int check_email(char email[],AddressBook *addressBook){
    int i=0;
    while(i<addressBook->contactCount){
         if(strcmp(email,addressBook->contacts[i].email)==0){
            return 1;
         }
         i++;
    }
    return 0;
}

void createContact(AddressBook *addressBook)
{
    char name[30];
    int res;
    do{
        printf(BLUE "Enter the name :" RESET);
        scanf(" %[^\n]",name);
        res = validate_name(name);
    }while(res == 0);

    char phone[11];
    do{
        printf(BLUE "Enter the phone number :" RESET);
        scanf(" %[^\n]",phone);
        res = validate_num(phone,addressBook);
    }while(res == 0);
    
    char email[50];
    do{
        printf(BLUE "Enter the email id :" RESET );
        scanf(" %[^\n]",email);
        res = validate_email(email,addressBook);
    }while(res == 0);

strcpy(addressBook->contacts[addressBook->contactCount].name, name);
strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);
strcpy(addressBook->contacts[addressBook->contactCount].email, email);

addressBook->contactCount++;
printf(GREEN "Contact created successfully!!\n\n" RESET);
}

int search_by_name(AddressBook *addressBook){
    char Name[30];
    int count =0,i,index;
    printf(BLUE"Enter the name:"RESET);
    scanf(" %29[^\n]",Name);
    for(i=0;i<addressBook->contactCount;i++){
        if(strcmp(Name,addressBook->contacts[i].name)==0)
        {
            printf(CYAN "%d: %s|%s|%s\n\n" RESET,count+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            count++;
            index=i;
        }
    }
    if(count==0){
        printf(RED "There is no existing contact named %s\n\n " RESET,Name);
        return -1;
    }
    if(count==1){
       return index;
    }
    int select;
    printf(CYAN "There are totallty %d contacts have the same name as  %s\n\n" RESET,count,Name);
    printf(BLUE "Enter your choice to select:" RESET);
    scanf("%d",&select);
    printf("\n");
    if(select<1 || select>count){
       printf(RED "Invalid selection from the user!!!" RESET);
       return -1;
    }
    int match=1;
    for(int i=0;i<addressBook->contactCount;i++){
           if(strcmp(Name,addressBook->contacts[i].name)==0){
            if(match==select){
                printf(GREEN "Selected Contact is:\n\n" RESET);
                printf(CYAN " Name : %s\n Phone : %s\n Email : %s\n\n" RESET, addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                return i;
            }
            match++;
           }
    }
  
}

int search_by_number(AddressBook *addressBook){
    char Phone[11];
    printf( BLUE "Enter the phone number to search:" RESET);
    scanf("%s",Phone);
    printf("\n");
    for(int i=0;i<addressBook->contactCount;i++){
        if(strcmp(Phone,addressBook->contacts[i].phone)==0){
            printf(GREEN "Contact Found...\n\n" RESET);
            printf(CYAN"Name: %s\nNumber: %s\nEmail Id: %s\n\n" RESET,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            return i;
        }
    }
    printf(RED "Phone number not found\n\n" RESET);
    return -1;
}

int search_by_email(AddressBook *addressBook){
    char Email[50];
    printf(BLUE "Enter the email id to search:" RESET);
    scanf("%s",Email);
    printf("\n");
    for(int i=0;i<addressBook->contactCount;i++){
        if(strcmp(Email,addressBook->contacts[i].email)==0){
            printf(GREEN "Contact Found...\n" RESET);
            printf(CYAN "Name: %s\nNumber: %s\nEmail Id: %s\n\n" RESET,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            return i;
        }
    }
    printf(RED "Email not found\n\n" RESET);
    return -1;
}

void searchContact(AddressBook *addressBook) 
{
    int option;
    printf(BLUE"Select the option to search:\n  Serach By:\n    1.Name\n    2.Phone number\n    3.Email Id\n    4.Exit\n\n" RESET);
    scanf("%d",&option);
    if(option<1 && option>4){
        printf(RED "Invalid option entered!!" RESET);
        return;
    } 
    switch(option){
        case 1: search_by_name(addressBook);
                break;
        case 2: search_by_number(addressBook);
                break;
        case 3: search_by_email(addressBook);
                break;
        case 4:return;
    }
}

void editContact(AddressBook *addressBook)
{ 
    int n,index,res;
	printf(BLUE "Select the contact to edit:\n   1.By name\n   2.By phone number\n   3.By email id\n   4.Exit\n" RESET);
    scanf("%d",&n);
    printf("\n");
    if(n<1&&n>4){
        printf(RED "Invalid option entered!!" RESET);
        return;
    } 
    switch(n){
        case 1: index=search_by_name(addressBook);
                break;
        case 2: index=search_by_number(addressBook);
                break;
        case 3: index=search_by_email(addressBook);
                break;
        case 4:return;
    }
    if(index==-1){
        printf(RED "Contact not found!!\n"RESET);
        return;
    }
    printf(CYAN "Name: %s, Phone Number: %s,Email Id: %s\n\n " RESET,addressBook->contacts[index].name,addressBook->contacts[index].phone,addressBook->contacts[index].email);
    printf(BLUE "What do you want to Edit?\n1.Name\n2.Phone Number\n3.Email id\n\n" RESET);
    scanf("%d",&n);
    printf("\n");
    char NewName[31];
    char NewPhone[11];
    char NewEmail[50];
    switch(n){
        case 1: do{
                printf(BLUE "Enter the New Name :" RESET);
                scanf(" %[^\n]",NewName);
                printf("\n");
                res = validate_name(NewName);
                }while(res == 0);
                strcpy(addressBook->contacts[index].name,NewName);
                break;


        case 2: do{
                printf(BLUE "Enter the New Number :" RESET );
                scanf(" %[^\n]",NewPhone);
                printf("\n");
                res = validate_num(NewPhone,addressBook);
                }while(res == 0);
                strcpy(addressBook->contacts[index].phone,NewPhone);
                break;


        case 3: do{
                printf(BLUE"Enter the New Email :"RESET );
                scanf(" %[^\n]",NewEmail);
                printf("\n");
                res = validate_email(NewEmail,addressBook);
                }while(res == 0);
                strcpy(addressBook->contacts[index].email,NewEmail);
                break;
    
    }
    printf("Contact edited succesfully!\n\n");
}

void deleteContact(AddressBook *addressBook)
{
	int n,index;
    char res[4];
	printf(BLUE "How do you want find the contact to delete:\n   1.By name\n   2.By phone number\n   3.By email id\n   4.Exit\n\n" RESET);
    scanf("%d",&n);
    printf("\n");
    if(n<1&&n>4){
        printf(RED "Invalid option entered!!" RESET);
        return;
    } 
    switch(n){
        case 1: index=search_by_name(addressBook);
                break;
        case 2: index=search_by_number(addressBook);
                break;
        case 3: index=search_by_email(addressBook);
                break;
        case 4: return;
    }
    if(index==-1){
        printf(RED "Contact not found!!\n\n" RESET);
        return;
    }
    printf(CYAN"Name: %s| Phone Number: %s|Email Id: %s\n\n"RESET,addressBook->contacts[index].name,addressBook->contacts[index].phone,addressBook->contacts[index].email);
    printf(MAGENTA"Are you sure to delete this contact???\n"RESET);
    scanf("%s",res);
    printf("\n");
    if(strcmp(res,"YES")!=0 && strcmp(res,"Y")!=0 && strcmp(res,"Yes")!=0 && strcmp(res,"y")!=0 && strcmp(res,"yes")!=0){
    printf(RED "User refused to delete the contact!\n\n" RESET);
      return;
    }
    for(int i=index;i<addressBook->contactCount-1;i++){
        addressBook->contacts[i]=addressBook->contacts[i+1];
    }
    printf(GREEN"Contact deleted succesfully!\n\n"RESET);
    addressBook->contactCount--;
   
}
