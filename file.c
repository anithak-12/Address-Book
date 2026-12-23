#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
    FILE *fp=fopen("contacts.txt","w");
    if(fp==NULL){
        printf("Unable to open contacts.txt\n");
        return;
    }
    fprintf(fp,"#%d\n",addressBook->contactCount);
    for(int i=0;i<addressBook->contactCount;i++){
        fprintf(fp, "%s|%s|%s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
    fclose(fp);
}


void loadContactsFromFile(AddressBook *addressBook) {
     FILE *fp=fopen("contacts.txt","r");
    if(fp==NULL){
        printf("contacts.txt not found...");
        return;
    }
    fscanf(fp,"#%d",&addressBook->contactCount);
    int i=0;
    while(i<100 && fscanf(fp," %29[^|]|%10[^|]|%49[^\n]",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email)==3){
        i++;
    }
    addressBook->contactCount=i;
    fclose(fp);
}