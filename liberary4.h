#ifndef LIBERARY4_H
#define LIBERARY4_H

#define MaxUsers 100
#define MaxLength 50

// User structure for security system
struct User {
    char pass[MaxLength];
    int Score;
    char email[MaxLength];
    char user_name[MaxLength];
};

// Text analysis functions
int countUppercase(char text[]);
int countLowercase(char text[]);
int countDigits(char text[]);
float percentUppercase(char text[]);
int textLength(char text[]);
void displayTextStats(char text[]);

// Password security functions
int veryStrongPassword(char pass[]);
int passwordScore(char pass[]);
void generateRandomPassword(int length, char pass[]);

// Key generation functions
void generateKey(int length, char key[]);
void generateHexKey(int length, char key[]);
int isHexKey(char key[]);

// User security analysis
float averageScore(struct User users[], int n);
void displaySecurityReport(struct User users[], int n);
int countStrongUsers(struct User users[], int n);
void top3Passwords(struct User users[], int n);
int globalSecurityLevel(struct User users[], int n);

// Format validation
int checkEmailFormat(char email[]);
int checkLoginFormat(char name[]);

// Security tips
void showSecurityTips();

#endif
