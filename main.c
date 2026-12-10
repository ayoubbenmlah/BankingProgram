#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>
#include <unistd.h>


int  appeand_user_data_to_file();
int  delete_data_base();
int  delete_user_from_data_base();
int  display_useres();

typedef struct{
  char username[50];
  double balance; 
  
}user_data_structure;


int main(){
  bool is_running=true;
  char user_choice='\0';
  printf("-------------Welcode to our Bank employe interface-------------\n");
  printf("What services would you like to access?\n");
  printf("1.Add new customers to our data base.\n");
  printf("2.delete a customer from the data base\n");
  printf("3.delete data base\n");
  printf("4.Display_useres\n");
  printf("5.Exit program\n");
  do{
    printf("Enter choice: ");
    scanf(" %c",&user_choice);
    getchar();
    switch(user_choice){
      case '1':
        appeand_user_data_to_file();
      break; 
      case '2':
        delete_user_from_data_base();
        break;
      case '3':
        delete_data_base();
        break;
      case '4':
        display_useres();
        break;
      case '5':
        printf("Exiting program.\n");
        is_running=false;
        break;
      default:
        printf("Error!!\n");
        break;
    }
    
  }while(is_running);
  return 0;
}


int  appeand_user_data_to_file(){
  user_data_structure user_data;

  FILE *pFile=fopen("Data_set.dat","ab");
  if(pFile==NULL){
    printf("Error code 107!\n");
    return 1;
  }

  char user_choice='\0';
  do{

      printf("Username: ");
      fgets(user_data.username,sizeof(user_data.username),stdin);
      user_data.username[strcspn(user_data.username,"\n")]='\0';
      //strcpn will find (y in x) or (x,y)
      printf("Successfuly added user -----> %s\n",user_data.username);

      printf("Enter balance: ");
      scanf("%lf",&user_data.balance);
      printf("Successfuly added Balance of ----->$%.2lf\n",user_data.balance);

      printf("Do you want to Add a new users(Y/N): ");
      scanf(" %c",&user_choice);
      getchar();
      fprintf(pFile,"{%s,$%.2lf}\n",user_data.username,user_data.balance);
      fprintf(pFile,"%s","----------------------------------------\n");
      printf("----------------------------------------\n");
      
    }while(toupper(user_choice)=='Y');

    fclose(pFile);
    pFile=NULL;
}

int  delete_data_base(){
  char user_choie='\0';
  printf("Are you sure you want to delete the data base(Y/N): ");
  scanf("%c",&user_choie);
  
  if(toupper(user_choie)=='Y'){
    FILE *fpointer=fopen("Data_set.dat","wb");
    if(fpointer==NULL){
      printf("Error code 107!\n");
      return 1;
    }

    fprintf(fpointer,"%s","");
    printf("Data base deleted\n");
    printf("----------------------------------------\n");
    fclose(fpointer);
    fpointer=NULL;
  }else{
    printf("Canceled Deletion\n");
    printf("----------------------------------------\n");
  
  }
  
}

//this code below sucks and need work to do later.²

int  delete_user_from_data_base(){
  FILE* pFile=fopen("Data_set.dat","rb");
  FILE* Updated_Data_base=fopen("Updated_Data_base.dat","wb");

  if(pFile==NULL || Updated_Data_base==NULL){
    printf("Error opening Data set!!\n");
    return 1;
  }
  char user_choice[50];
  char buffer[1024];
  printf("Which user would you like to delete: ");
  fgets(user_choice,sizeof(user_choice),stdin);
  user_choice[strcspn(user_choice,"\n")]='\0';
  getchar();
  
  while(fgets(buffer,sizeof(buffer),pFile)!=NULL){
    //it's only reading the first line of the txt file therfor outputing a "user not found" since it is not even getting past the first user 
    //this probably has something to do with the string data type given i need to work more on this aspect.
    if(strstr(buffer,user_choice)!=NULL){
      fprintf(Updated_Data_base,"%s",buffer);
    }else{
      printf("user not found \n");
      return 1;
    }
      printf("User deleted successfully.\n");
    fclose(Updated_Data_base);
    fclose(pFile);
    pFile=NULL;
    Updated_Data_base=NULL;
    return 0;
  } 
}

int display_useres(){
  FILE *pfile=fopen("Data_set.dat","rb");
  char buffer[1024];
  int counter=0;
  if(pfile==NULL){
    printf("Error Opening data set");
    return 1;
  }else{ 
    while(fgets(buffer,sizeof(buffer),pfile)!=NULL){
      printf("User %s",buffer);
    }
  fclose(pfile);
  pfile=NULL;

  return 0;
}
}


