#ifndef USER_MANAGEMENT_H 
#define USER_MANAGEMENT_H
#include <stddef.h>
typedef struct {
char name[20];
char password[20];
int role;// 0: user, 1: admin
int state;// 0: active, 1: blocked
}User;
void initUsers(User users[], int n);
void displayUsers( User users[], int n);
void addUser( User users[], int n);
void deleteUser( User users[], int n, char name[]); 
int searchUser( User users[], int n, char name[]);
void changePassword( User users[], int n, char name[]);
void blockUser( User users[], int n, char name[]);
 void unblockUser( User users[], int n, char name[]);
int checkLogin( User users[], int n, char name[], char pass[]);
void saveUsers( User users[], int n);
void loadUsers( User users[], int n);
int stringLength(char str[]);
int containsUppercase(char str[]);
int containsLowercase(char str[]);
int containsDigit(char str[]);
int containsSymbol(char str[]);
void changeRole( User users[], int n, char name[], int role);
void listAdmins( User users[], int n);
int isValidPassword(char pass[]);
void userStatistics( User users[], int n);
void saveUsers( User users[], int n);
void loadUsers( User users[], int n);
#endif


