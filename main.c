#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
typedef struct{
  char username[50];
  double balance; 
}user_data_structure;

int main(){
  user_data_structure user_data;
  printf("Welcome to the bank of Insert_name\n");
  FILE *pFile=fopen("Data_set.txt","w");
  
  char user_choice='\0';
  do{
    
      printf("Username: ");
      fgets(user_data.username,sizeof(user_data.username),stdin);
      user_data.username[strlen(user_data.username)-1];
      printf("Successfuly added user -----> %s\n",user_data.username);
      printf("Enter balance: ");
      scanf("%lf",&user_data.balance);
      printf("Successfuly added Balance of ----->%lf\n",user_data.balance);

      printf("Do you want to Add a new users(Y/N): ");
      scanf(" %c",&user_choice);
      
    }while(toupper(user_choice)!='Y');

    fclose(pFile);
    return 0;
  }

