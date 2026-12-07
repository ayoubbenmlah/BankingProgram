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
  char user_choice='\0';
  printf("Welcome to the bank of Insert_name\n");
  FILE *pFile=fopen("Data_set.txt","w");

  if(pFile==NULL){
    printf("Error reading files!!\n");
    return 1;
  }
  do{

      printf("Enter Username: ");
      scanf(" %c",&user_choice);
      
      getchar();
      fgets(user_data.username,sizeof(user_data.username),stdin);
      user_data.username[strlen(user_data.username)-1];
      printf("%s\n",user_data.username);

      printf("Enter balance: ");
      scanf("%lf",&user_data.balance);
      printf("%.2lf\n",user_data.balance);

      printf("Do you want to continue filling out users(Y/N): ");
      scanf(" %c",&user_choice);
    }while(user_choice!='y' && user_choice!='Y');
}

