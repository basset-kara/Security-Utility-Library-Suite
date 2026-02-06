#include<stdio.h>
#include<string.h>
#include <stdlib.h>
#include <time.h>
#include "liberary4.h"



int countUppercase(char text[]){
	int i=0,c=0;
	while( text[i] != '\0'){
		if(text[i] >= 'A' && text[i] <= 'Z') c++; 
		i++;
	}
	return c;
	}
	
	
	
int countLowercase(char text[]){
	int i=0,c=0;
	while( text[i] != '\0'){
		if(text[i] >= 'a' && text[i] <= 'z') c++; 
		i++;
	}
	return c;	
}


int countDigits(char text[]){
	int i=0,c=0;
	while( text[i] != '\0'){
		if(text[i] >= '0' && text[i] <= '9') c++; 
		i++;
	}
	return c;
}


	
float percentUppercase(char text[]){
	int uppernum,i=0,c=0;
	
	while(text[i] != '\0'){
		c++;i++;
	}
	uppernum = countUppercase(text);
	if( c == 0) return 0;
	return (float)uppernum / c *100 ;
}



int textLength(char text[]){
	int i=0,c=0;
	while (text[i] != '\0'){
		c++; i++;
	}
	return c;
}



void displayTextStats(char text[]){
	int Length,Lowercase,Digits,Uppercase,Others;
	float PercUpper;
	
	Length = textLength(text);
	Lowercase = countLowercase(text);
	Uppercase = countUppercase(text);
	PercUpper = percentUppercase(text);
	Digits= countDigits(text);
	Others = Length - Uppercase - Digits - Lowercase;
	
	printf("the length of the text is : %d \n",Length )  ;
	printf("the number of lowercase is : %d \n", Lowercase)  ;
	printf("the number of uppercase is : %d \n", Uppercase ) ;
	printf("the number of digits is : %d \n", Digits ) ;
	printf("the number of symbols is : %d \n ", Others ) ;
	printf("the percentage of uppercase is : %f \n", PercUpper ) ;
	
}


int veryStrongPassword(char pass[]){
	int flag = 1;
	int Length,Lowercase,Digits,Uppercase,Others;
	
	Length = textLength(pass);
	Lowercase = countLowercase(pass);
	Uppercase = countUppercase(pass);
	Digits= countDigits(pass);
	Others = Length - Uppercase - Digits - Lowercase;
	
	if( Length < 8) flag = 0;
	if( Lowercase == 0) flag = 0;
	if( Uppercase == 0) flag = 0;
	if( Digits == 0) flag = 0;
	if( Others == 0) flag = 0;
	
	if(flag == 1) return 1;
	return 0;
}



void generateKey(int length, char key[]) {
    const char charset[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "abcdefghijklmnopqrstuvwxyz"
        "0123456789"
		"+/*-()><}{[]!@#$^%&*~|\?/";

    int i,charsetSize = sizeof(charset) - 1;

    for (i = 0; i < length; i++) {
        key[i] = charset[rand() % charsetSize];
    }

    key[length] = '\0'; 
}


int isHexKey(char key[]){
	const char HexForm[]= "0123456789ABCDEF";
	int i=0,j=0,flag;
	
	while(key[i] != '\0'){
		flag=0;
		while(HexForm[j] != '\0'){
			if(key[i] == HexForm[j]) flag=1;
			j++;
		}
		j=0;if(!flag) return 0;
		i++;
	}
	
	return(1);
}


void generateRandomPassword(int length, char pass[]){
	const char charset[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "abcdefghijklmnopqrstuvwxyz"
        "0123456789"
		"+/*-()><}{[]!@#$%^&*~|\?/";

    int i,IsStrong,charsetSize = sizeof(charset) - 1;
    IsStrong=0;
while(IsStrong == 0 ){
    for (i = 0; i < length; i++) {
        pass[i] = charset[rand() % charsetSize];
    }

    pass[length] = '\0';
    
    IsStrong=veryStrongPassword(pass);
    }
}




int passwordScore(char pass[]){
	
	int Length,Lowercase,Digits,Uppercase,Others,Score = 0;
	
	Length = textLength(pass);
	Lowercase = countLowercase(pass);
	Uppercase = countUppercase(pass);
	Digits= countDigits(pass);
	Others = Length - Uppercase - Digits - Lowercase;
    
    if( Length < 8) return 0;
    if( Length >= 8) Score += 10;
    if( Length >= 10) Score += 10;
    if( Lowercase >= 1) Score += 20;
    if( Uppercase >= 1) Score += 20;
    if( Digits >= 1) Score += 20;
    if( Others >= 1) Score += 20;
    
    return Score; // max = 100;
}



float averageScore(struct User users[], int n){
	int i ,GlobalScore=0;
	
	if( n==0 ) return ( 0.00); 
	
	for( i=0 ; i<n ; i++){
		GlobalScore += users[i].Score;
	}
	
	return( (float)GlobalScore / n);
}


void displaySecurityReport(struct User users[], int n){
	int i;
	int VeryWeak=0,Weak=0,Medium=0,Strong=0,VeryStrong=0;
	float Average=0;
	for(i=0; i<n; i++){

	users[i].Score = passwordScore(users[i].pass);
	if(users[i].Score >=0 && users[i].Score <= 20) VeryWeak += 1;
	if(users[i].Score >20 && users[i].Score <= 40) Weak += 1;
	if(users[i].Score >40 && users[i].Score <= 60) Medium += 1;
	if(users[i].Score >60 && users[i].Score <= 80) Strong += 1;
	if(users[i].Score >80 && users[i].Score <= 100) VeryStrong += 1;
	
	
		}
	Average = averageScore(users,n);
	printf ("THE REPORT OF PASSWORDS SCORE: \n")	;
		printf("the average of the users's password score is %.2f \n ",Average);
		if(Average>=0 && Average <=20 ) printf("Your group Average Passwords is very weak! be careful !! \n");
		if(Average>20 && Average <=40 ) printf("Your group Average Passwords is weak! be careful !! \n ");
		if(Average>40 && Average <=60 ) printf("Your group Average Passwords is not strong enaugh! \n");
		if(Average>60 && Average <=80 ) printf("Your group Average Passwords is  strong! \n  ");
		if(Average>80 && Average <=100 ) printf("Your group Average Passwords is very strong! You are almost secure ! \n");

		printf("Users with very weak passwords : %d \n",VeryWeak);
		printf("Users with  weak passwords : %d \n",Weak);
		printf("Users with medium-strength passwords : %d \n",Medium);
		printf("Users with strong passwords : %d \n",Strong);
		printf("Users with very strong passwords : %d \n",VeryStrong);
}


int countStrongUsers(struct User users[], int n){
	int i ,c=0;
	for(i=0;i<n;i++){
		if( veryStrongPassword(users[i].pass)) c++;
	}
return c;
}

void showSecurityTips(){

    printf("General security advice:\n");
    printf("1) Use long, unique passwords or passphrases for every account.\n");
    printf("2) Enable two-factor authentication (2FA/MFA) whenever possible.\n");
    printf("3) Do not reuse passwords across different sites.\n");
    printf("4) Avoid clicking suspicious links or attachments (phishing).\n");
    printf("5) Keep your OS, browser, and apps updated.\n");
    printf("6) Use a reputable password manager instead of writing passwords down.\n");
    printf("7) Lock your devices with PIN/biometrics and never leave them unattended.\n");

}

int checkEmailFormat(char email[]){
int i=0 ,c=0 , induct1 , induct2 ; 

if( email[0] == '@') return 0;// @ميبداش ب 
while( email[i] != '\0'){
      if( email[i] == '@') {c++; induct1 = i ;}
	  i++;
}
if( c != 1) return 0; //وحدة برك  @ لازم تكون كاينة 
i = induct1 + 1 ;c=0;
if( email[i] == '.') return 0;// لو كاين نقطة مباشرة بعد علامة @
i++;

while( email[i] != '\0'){
	if( email[i] == '.') {c++ ;induct2 = i ;}
	i++;
}
if (c<1 ) return 0; // @ لازم نقطة على الاقل بعد 

i= induct2 + 1;c=0;
while( email[i] != '\0'){
	c++;i++;
}
if ( c<2 ) return 0; // لازم على الاقل حرفين بعد اخر نقطة dz, com , org ...
i=0;
while ( email[i] != '\0'){
	if (email[i] == ' ' ) return 0; // لازم ميكونش كاين espace
	i++;
}
return 1 ;
}

int checkLoginFormat(char name[]){
      int i=0,j,flag,k;
	  char ValidLetters[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ.-_" ;
	  char *InvalidWords[] = {"admin","root","administrator","support","help","system","guest","test","webmaster","info"} ;
	   
	while( name[i] != '\0'){
			flag = 0;
		 for ( j = 0 ; j<55 ; j++){
			if (name[i] == ValidLetters[j]) flag = 1;
		 }
		 if( flag == 0) return 0;
		 i++;
	}
    for( k = 0 ; k < 10 ; k++){
	if( strstr( name , InvalidWords[k] ) != NULL ) return 0;
}

if (textLength(name) < 4 || textLength(name)> 20) return 0 ; // ممنوع اقل من 4 احرف 

if( name[0] =='_' || name[0] == '-' || name[0] == '.') return 0;// ممنوع اسم مستخدم يبدا برمز حتى لو كان الرمز هذا مسموح 
if( name[textLength(name) -1] =='_' || name[textLength(name)-1] == '-' || name[textLength(name)-1] == '.') return 0;// ممنوع اسم مستخدم ينتهي برمز حتى لو كان الرمز هذا مسموح 
if(countDigits(name) == textLength(name) ) return 0; //مراجعة الشرط مع صهيب لان الشرط الذي يليه يجعل هذا الشرط بدون فائدة ..................غير مسموح اسم مستخدم عبارة عن ارقام فقط ............................. 
if( countUppercase(name) == 0 && countLowercase(name) == 0 ) return 0; // لازم يكون موجود على الاقل حرف واحد 

return 1 ; 
}


void generateHexKey(int length, char key[]){
int i ;
const char Hex[] = "0123456789ABCDEF";

for( i = 0 ; i < length ; i++ ){
	key[i] = Hex[rand() % 16]; 
}
key[length] = '\0';

	printf("%s\n",key);


}





void top3Passwords(struct User users[], int n) {
    int i, j;
    struct User temp;

  
    for (i = 0; i < n - 1; i++) {
        for (j = 0 ; j < n; j++) {
            if (users[j].Score > users[i].Score) {
                temp = users[i];
                users[i] = users[j];
                users[j] = temp;
            }
        }
    }

    printf("Top 3 passwords:\n");

    for (i = 0; i < n && i < 3; i++) {
        printf("%d %s (Score = %d)\n",
               i + 1,
               users[i].pass,
               users[i].Score);
    }
}

int globalSecurityLevel(struct User users[], int n){
	float average;
	int level; 
    average = averageScore(users, n);
	if( average >=0 && average <10) level = 0; 
	else if( average >=10 && average <20) level = 1; 
	else if( average >=20 && average <30) level = 2; 
	else if( average >=30 && average <40) level = 3; 
	else if( average >=40 && average <50) level = 4; 
	else if( average >=50 && average <60) level = 5; 
	else if( average >=60 && average <70) level = 6; 
	else if( average >=70 && average <80) level = 7; 
	else if( average >=80 && average <90) level = 8; 
	else if( average >=90 && average <100) level = 9; 
	else level = 10; 
	return level; 
}
