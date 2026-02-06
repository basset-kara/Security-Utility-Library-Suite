#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "crypto.h"


// liberaty one : encryption : 
void inputMessage( Message *m){
    printf("pleas eneter your message sir \n");
    fgets(m->text,sizeof(m->text),stdin);//fgets give the new line character at the end
    //we need to remove it
    m->text[strcspn(m->text, "\n")] = '\0';
    m->length=strlen(m->text);
}
void displayMessage( Message m){
    printf("%s\n",m.text);
}
int isUppercase(char c){
    for(int i=65;i<=90;i++){
        if(c==i) return 1;
    }
    return 0;
}
int isLowercase(char c){
    for(int i=97;i<=122;i++){
        if(c==i) return 1;
    }
    return 0;
}

int isAlphabetic(char c){
        if( isUppercase(c) || isLowercase(c) )return 1;
    else return 0;
}

void toUppercase( Message *m){
    
    for(int i =0 ; i<m->length;i++){
        if(isLowercase(m->text[i])) m->text[i]=m->text[i]-32;

    }
}
void toLowercase( Message *m){

    for(int i =0 ; i<m->length;i++){
        if(isUppercase(m->text[i])) m->text[i]=m->text[i]+32;

    }
}
void reverseMessage( Message *m){
    int j=m->length-1  ;
    char temp;
    for (int i =0; i<j;i++){
     temp=m->text[i];
        m->text[i]=m->text[j];
        m->text[j]=temp;
        j--;
    }
}
void RemoveSpaces(Message *m) {
    size_t write = 0;

    for (size_t read = 0; m->text[read] != '\0'; read++) {
        if (m->text[read] != ' ')
            m->text[write++] = m->text[read];
    }

    m->text[write] = '\0';
    m->length = write;
}

void encryptCesar( Message *m, int key){
        for(int i=0;i<m->length;i++){
            if(isUppercase(m->text[i])){
                m->text[i]=((m->text[i]-65+key)%26)+65;
            }
            else if(isLowercase(m->text[i])){
                m->text[i]=((m->text[i]-97+key)%26)+97;
            }
        }
    }
void decryptCesar( Message *m, int key){
        for(int i=0;i<m->length;i++){
            if(isUppercase(m->text[i])){
                m->text[i]=((m->text[i]-65-key+26 )%26)+65;//+26 to avoid negative values
            }
            else if(isLowercase(m->text[i])){
                m->text[i]=((m->text[i]-97-key+26)%26)+97;
            }
        }
    }
void encryptXOR( Message *m, int key){
        for (size_t i=0;i<m->length;i++){
            m->text[i]=m->text[i]^key;
        }
    }
void decryptXOR(Message *m, int key){
    for (size_t i=0;i<m->length;i++){
            m->text[i]=m->text[i]^key;
        }



}
void encryptSubstitution( Message *m, char key[26]){
    for(size_t i=0; i<m->length;i++){
        if(isUppercase(m->text[i]))  m->text[i]+=32;//convert to lowercase
         if(isLowercase(m->text[i]))m->text[i]=key[m->text[i]-97];
    }}
          
    void decryptSubstitution( Message *m, char key[26]){
    for(size_t i =0 ;i<m->length;i++){
        if(isLowercase(m->text[i]))
        {
            for(int j=0;j<26;j++){
                if(m->text[i]==key[j]){
                    m->text[i]=j+97;
                    break;
                }
            }
        }
    }
}
int isValidKey(char key[26]){
    for(size_t i =0; i<25;i++){
        for(size_t j=i+1;j<26;j++){
            if(key[i]==key[j])return 0;
        }
    }
return 1;
}
    int compareMessages( Message m1,Message m2){
        if(m1.length==m2.length){
            for(size_t i=0;i<m1.length;i++){
                if(m1.text[i]!=m2.text[i])return 0;
            }
        }
        else return 0;
return 1;
}
int countCharacter( Message m, char c){
    int counter=0;
    for (size_t i=0;i<m.length;i++){
        if(c==m.text[i])counter++;
    }
return counter;

}

void frequencyAnalysis( Message m){
    char appearence[26]={0};
    RemoveSpaces(&m);toLowercase(&m);
    for(size_t i=0;i<m.length;i++){
         if(isAlphabetic(m.text[i])){
         if(appearence[m.text[i]-97]!=0)continue;
                    
        else {
            appearence[m.text[i]-97]=1;
            printf("the frequency of %c =%d \n",m.text[i],countCharacter(m,m.text[i]));
                     }
    }     
    } 
    
 }
     
double coincidenceIndex( Message m){
    if (m.length < 2) return 0.0;
    int freq[26]={0};
    double ic=0.0;
    RemoveSpaces(&m);toLowercase(&m);
    for(size_t i=0;i<m.length;i++){
         if(isAlphabetic(m.text[i])){
            freq[m.text[i]-97]++;//counting frequency of each letter
         }
    }
    for(size_t j=0;j<26;j++){
        ic+= (freq[j]*(freq[j]-1));
    }
    ic=ic/(m.length*(m.length-1));
    return ic;

}























