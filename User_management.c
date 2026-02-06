#include<stdio.h>
#include<string.h>
#include <ctype.h>
#include "User_management.h"

void initUsers(User users[], int n){
   int i;
    for (i = 0; i < n; i++) {
        
        users[i].name[0] = '\0';
        users[i].password[0] = '\0';

        // default role and state
        users[i].role = 0;   // normal user
        users[i].state = 1;  // blocked
    }
  

}
void displayUsers( User users[], int n){
    int i;
    for (i = 0; i < n; i++) {
    if(users[i].name[0]=='\0'){continue;}
        char roleStr[10];
        char stateStr[10];  
        if(users[i].role == 0)
            strcpy(roleStr, "User");
        else
            strcpy(roleStr, "Admin");
        if(users[i].state == 0)
            strcpy(stateStr, "Active");
        else
            strcpy(stateStr, "Blocked");    


        printf("\nUser %d: Name='%s', Password='<hidden>', Role=%s, State=%s\n", 
               i+1, users[i].name, roleStr, stateStr);
    }
}
void addUser( User users[], int n){
    int i=0; char confirm=5;
    char temppass[20];
    for(i;i<n;i++){
       if(users[i].name[0]=='\0'){
        printf("Sir , enter your information please:");
        printf("\nthe name(it must be less then 20 char):");
        do{
        fgets(users[i].name, sizeof(users[i].name), stdin);
        users[i].name[strcspn(users[i].name, "\n")]='\0' ; /**  remove newline character**/
        }while(users[i].name[0]=='\n'||users[i].name[0]=='\0');

         printf("the password:");
        fgets(temppass, sizeof(temppass), stdin);
       temppass[strcspn(temppass, "\n")] = '\0'; // remove newline character 
        printf("confirm the password:");
        fgets(users[i].password, sizeof(users[i].password), stdin);
                    users[i].password[strcspn(users[i].password, "\n")] = '\0';

        if(strcmp(temppass, users[i].password) != 0){
             do{
             printf("they didn't match try again sir\n confirm the password:");
        fgets(users[i].password, sizeof(users[i].password), stdin);
                    users[i].password[strcspn(users[i].password, "\n")] = '\0'; 
        
         confirm--;} while (confirm>0 && strcmp(temppass, users[i].password) != 0);
         if (confirm==0){printf("you have reach the limite ,try again sir\n");users[i].name[0]='\0'; return;}
        }

         printf("enter the statue of this role:");
            int c;
         do{
        printf("\n 0: user");
        printf("\n 1: admin");
        printf("\nYour choice: "); 
        scanf("%d",&users[i].role);}
        
        while ((c = getchar()) != '\n' && c != EOF);

        while(users[i].role!=0 && users[i].role!=1);

        printf("enter the state of this user:");
        do{
        printf("\n 0: active");
        printf("\n 1: blocked");
        printf("\nYour choice: "); 
        scanf("%d",&users[i].state);
        while ((c = getchar()) != '\n' && c != EOF);
        }while(users[i].state!=0 && users[i].state!=1);
        printf("User added successfully.\n");
         return; 

       } 
    }
    printf("the user list is full\n");
    return;
}

void deleteUser( User users[], int n, char name[]){
    int i=0;
    for(i=0;i<n;i++){
        if(strcmp(name,users[i].name)==0){users[i].name[0]='\0';printf("\nuser'%s' has been deleted\n ",name);return;}

    }
    printf("\nthere is no user with the name %s \n",name);return;

}
int searchUser( User users[], int n, char name[]){
    int i;
    for (i = 0; i < n; i++) {
        if (strcmp(users[i].name, name) == 0) {
            return i; // User found, return index
        }
    }
    return -1; // there is no index negative so the user is not found :)
}
void changePassword( User users[], int n, char name[]){
    char oldpass[20],confirmpass[20],newpass[20];
    int failedlog=4;
      
        int index = searchUser(users, n, name);
    if (index == -1) {
        printf("User '%s' not found.\n", name); return;}
    else{
        printf("enter the old password:");
        fgets(oldpass, sizeof(oldpass), stdin);
        oldpass[strcspn(oldpass, "\n")] = '\0'; 
        if(strcmp(oldpass,users[index].password)!=0){
            for(failedlog=4;failedlog>0 &&(strcmp(oldpass, users[index].password) != 0) ;failedlog--){

            printf("incorrect password\n please try again; %d attempts left\n",failedlog);
            fgets(oldpass, sizeof(oldpass), stdin);
            oldpass[strcspn(oldpass, "\n")] = '\0'; }

            if (failedlog==0){printf("you have reach the limite ,try again sir\n");return;}
            }
        
        
            printf("enter the new password:");
            fgets(newpass, sizeof(newpass), stdin);
            newpass[strcspn(newpass, "\n")] = '\0';

            printf("enter the password again sir:");
            fgets(confirmpass,sizeof(confirmpass),stdin);
            confirmpass[strcspn(confirmpass, "\n")]= '\0';

            if((strcmp(newpass, confirmpass) != 0)){
                failedlog=6;
                do{
                    printf("they didn't match try again sir; You still have %d attempts left\n.",failedlog);
                    failedlog--;
                    fgets(confirmpass,sizeof(confirmpass),stdin);
                        confirmpass[strcspn(confirmpass, "\n")]= '\0';
            } while(failedlog>0 &&(strcmp(newpass, confirmpass) != 0)); 

             if (failedlog==0){printf("your password didn't match sir try again later ");return;}
             else{
                strcpy(users[index].password,newpass);
                printf("your password has been changed successfully\n");return;}
        } strcpy(users[index].password,newpass);
        printf("your password has been changed successfully\n");return;

         }


             }
                                                        
int checkLogin( User users[], int n, char name[], char pass[]){

    int index = searchUser(users, n, name);
    if (index == -1) {
        return 0; 
    }
    if (strcmp(users[index].password, pass) == 0) {
        return 1; 
    }
    return 0; 
}



void blockUser( User users[], int n, char name[]){
    char res[10],adminame[20],pass[20];
    printf("you must be an admin to block a user\n please enter your admin credentials\n");
    
        printf("enter your name:");
        fgets(adminame,sizeof(adminame),stdin);
        adminame[strcspn(adminame,"\n")]='\0';

          printf("enter your password:");
          fgets(pass,sizeof(pass),stdin);
        pass[strcspn(pass,"\n")]='\0';

        if(checkLogin(users,n,adminame,pass)==0){printf("incorrect name or password\n");return;}
        int index=searchUser(users,n,adminame);
        if(users[index].role==0){printf("you don't have the permission");return;}
        index=searchUser(users,n,name);
        if(index==-1){printf("there is no user with this name");return;}
        users[index].state=1;
        printf("the user %s has been blocked successfully",name);
        return;
    }
    
 void unblockUser( User users[], int n, char name[]){
    char res[10],adminame[20],pass[20];
 printf("you must be an admin to unblock a user\n please enter your admin credentials\n");
    
        printf("enter your name:");
        fgets(adminame,sizeof(adminame),stdin);
        adminame[strcspn(adminame,"\n")]='\0';

          printf("enter your password:");
          fgets(pass,sizeof(pass),stdin);
        pass[strcspn(pass,"\n")]='\0';

        if(checkLogin(users,n,adminame,pass)==0){printf("incorrect name or password\n");return;}
        int index=searchUser(users,n,adminame);
        if(users[index].role==0){printf("you don't have the permission");return;}
        index=searchUser(users,n,name);
        if(index==-1){printf("there is no user with this name");return;}
        users[index].state=0;
        printf("the user %s has been unblocked successfully",name);
        return;





 }
void changeRole( User users[], int n, char name[], int role){
    char adminame[20],pass[20];
     printf("you must be an admin change the role of  a user\n please enter your admin credentials\n");
    
        printf("enter your name:");
        fgets(adminame,sizeof(adminame),stdin);
        adminame[strcspn(adminame,"\n")]='\0';

          printf("enter your password:");
          fgets(pass,sizeof(pass),stdin);
        pass[strcspn(pass,"\n")]='\0';

        if(checkLogin(users,n,adminame,pass)==0){printf("incorrect name or password\n");return;}
        int index=searchUser(users,n,adminame);
        if(users[index].role==0){printf("you don't have the permission");return;}
        index=searchUser(users,n,name);
        if(index==-1){printf("there is no user with this name");return;}
        users[index].role=role;
        printf("the role of  %s  has been changed  successfully",name);
        return;
}
void listAdmins( User users[], int n){
    int i;
    printf("List of Admin Users:\n");
    for (i = 0; i < n; i++) {
        if (users[i].role == 1) { // Check if the user is an admin
            printf("Name: %s, State: %s\n", users[i].name, users[i].state == 0 ? "Active" : "Blocked");
        }
    }
}
int stringLength(char str[]){
    int length = 0;
    while (str[length] != '\0') {
        length++;
    }
    return length;
}
int containsUppercase(char str[]){
    int i=0;
    while(str[i]!='\0'){
        if(str[i]>='A' && str[i]<='Z'){
            return 1;
        }
        i++;
    }
    return 0;
}
int containsLowercase(char str[]){
    int i=0;
    while(str[i]!='\0'){
        if(str[i]>='a' && str[i]<='z'){
            return 1;
        }
        i++;
    }
    return 0;
}
int containsDigit(char str[]){
    int i=0;
    while(str[i]!='\0'){
        if(str[i]>='0' && str[i]<='9'){
            return 1;
        }
        i++;
    }
    return 0;
}
int containsSymbol(char str[]){
    int i=0;
    while(str[i]!='\0'){
        if((str[i]>='!' && str[i]<='/') || (str[i]>=':' && str[i]<='@') || (str[i]>='[' && str[i]<='`') || (str[i]>='{' && str[i]<='~')){
            return 1;
        }
        i++;
    }
    return 0;
}

int strongPassword(char pass[]){
    if(containsSymbol( pass)&& containsUppercase( pass)&& containsLowercase( pass)&& containsDigit( pass)&&stringLength( pass)>=8){
        return 1;
    }
    return 0;
}

void userStatistics( User users[], int n){
int admin=0,usee=0,act=0,block=0,i,realn=0;
for (i=0;i<n;i++){
if(users[i].name[0]!='\0')realn++;else continue;
if(users[i].role)admin++;else usee++;
if(users[i].state)block++;else act++;
}
printf("users statistics:\n the number od users is %d \nthe number of admins is %d\nthe number of normale users is %d\nthe number of active users is %d\nthe number of blocked users is %d",realn,admin,usee,act,block);

}
void saveUsers( User users[], int n){
    char filename[300],c;
    fflush(stdin);// to clear the input buffer
   printf("where you want save you files ");
    fgets(filename,sizeof(filename),stdin);
    filename[strcspn(filename,"\n")]='\0';
    FILE *p=NULL;
    p=fopen(filename,"w+");
    if(p==NULL){printf("you didn't enter the name");return;}
    int i;
    for(i=0;i<n;i++){
        if(users[i].name[0]!='\0'){
        fprintf(p,"%s %s %d %d\n",users[i].name,users[i].password,users[i].role,users[i].state);
        }
    } fclose(p);
    printf("the users have been saved successfully\n");

}
void loadUsers( User users[], int n){
    char filename[300],c;
  fflush(stdin);
    printf("enter the file name to load the users from it:");
    
    fgets(filename,sizeof(filename),stdin);
    filename[strcspn(filename,"\n")]='\0';
    FILE *p=NULL;
    p=fopen(filename,"r");
    if(p==NULL){printf("there is no file with that name");return;}
    initUsers(users,n);
    int i=0;
    while(fscanf(p,"%s %s %d %d\n",users[i].name,users[i].password,&users[i].role,&users[i].state)==4 && i<n){
        i++;
    }
    fclose(p);
    printf("the users have been loaded successfully\n");

}







