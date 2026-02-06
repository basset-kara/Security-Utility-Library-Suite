#ifndef CRYPTO_H   
#define CRYPTO_H

#include <stddef.h> 

typedef struct {
    char text[200];
    int length;
} Message;

void inputMessage( Message *m);
void displayMessage( Message m);
int isUppercase(char c);
int isLowercase(char c);
int isAlphabetic(char c);
void toUppercase( Message *m);           
void toLowercase( Message *m);
void reverseMessage( Message *m);
void RemoveSpaces(Message *m);
void encryptCesar( Message *m, int key);  
void decryptCesar( Message *m, int key);  
void encryptXOR( Message *m, int key);   
void decryptXOR( Message *m, int key);    
void encryptSubstitution( Message *m, char key[26]);
void decryptSubstitution( Message *m, char key[26]);
int isValidKey(char key[26]);
int compareMessages( Message m1, Message m2);
int countCharacter( Message m, char c);
void frequencyAnalysis( Message m);
double coincidenceIndex( Message m);

#endif