#include<stdio.h>
#include<stdbool.h>
#include<math.h>
#include<time.h>
#include<stdlib.h>
#include "liberary2.h"
//Mathematical and security tools library

bool isEven(int n){
	if(n % 2 == 0)
	return(true);
	else return(false);
} 



bool isPrime(int n) {
    int i;

    if (n <= 1) return false;

    for (i = 2; i <= sqrt(n); i++) {
        if (n % i == 0)
            return false;
    }

    return true;
}
	
	
int gcd(int A, int B){
int c;

if(A<0) 
A=A*-1;
if(B<0)
B=B*-1;
if(A == 0 && B != 0)
{
	if(B>0) return(B);
	if(B<0) return(-B);
}
if (A != 0 && B == 0 ){

    if(A>0) return(A);
    if(A<0) return(-A);
}
if ( A == 0 && B == 0){

   return(0); // here we define gcd(0,0) = 0 by convention
}

	c=A % B;
while(c!=0){
	
	A=B;
	B=c;
	c=A % B;
}
	return(B);
}


int lcm(int a, int b){
	if ( a==0 || b==0) return 0;
	return( (a * b) / (gcd(a,b)));
}


int modExp(int base, int exp, int mod){
	//here we will work with the equivalence class instead of working with the function power 
	//because the power can be a big number then it is impossible to calculate the modulo.
	
	int i,classe ; 
	if (mod == 0) return 0;
if (exp == 0) return 1 % mod; 	

	classe = base % mod ; 
	for(i=1;i<exp;i++){
		
		classe = ((classe * base) % mod);
	}
	return(classe);
	
}




int factorial(int n){
	if(n>=0){

	int i, fact=1; 
	for(i=1;i<=n;i++){
		fact=fact*i;
	}
	return(fact);
		}
		return 0;
}



int sumDigits(int n){
	int sum = 0 ,d; 
	if (n<0) n=-n;
	while( n!= 0){
		d = n % 10 ; 
		sum = sum + d ; 
		n = n / 10 ; 
	}
	return(sum);
}



int reverseNumber(int n){
	int d,rev=0;
	if(n<0) n=-n;
	if(n== 0) return 0;
	while(n!=0){
		d=n%10;
		rev=(rev*10)+d;
		n=n/10;
	}
	return(rev);
}



bool isPalindromeNumber(int n){

	return (reverseNumber(n)== n) ;

}


int sumDivisors(int n){
	int i , sum=0;
if(n==0) return 0;
if(n<0)	n=-n;

	for(i=1;i<=n;i++){
		if( n % i == 0)
		sum+=i;
	}
	return(sum);
	
}



bool isPerfectNumber(int n){
	int div,sum=0,i; 
       for(i=1;i<n;i++){
    		if( n % i == 0)
	    	sum+=i;
	}
	if (sum == n) return(true);
	else return(false);
}



bool isArmstrong(int n){
	int c=0,temp,d,sum=0;
	temp=n;
	
	if (n<0) return false ; 
	
	while (n!=0){
		c++;
		n=n/10;
	}
	n=temp;
	while(n!=0){
		d = n % 10;
		sum=sum+pow(d,c);
		n=n/10;
	}
	n=temp;
	if(n == sum) return(true);
	else return(false);
}

 
 
int randomNumber(int min, int max){
	int temp;
	
	if (max < min){
		temp = max; 
		max = min ; 
		min = temp ; 
	}
	if( max >= min){
	
	//we have to generate a random number between to numbers : 
	//here the main idea is to use a random value which is called seed : 
	// to get a random seed we use the function time(NULL) which returns the number of seconds since 1/1/1970;
	srand(time(NULL)); // rand returns pseudo-random between 0 and RAND_MAX (selected by the compiler); it must be used once in the main() function because it will returns the same values if called more than one time at the same code ; 
	return(rand() % (max-min+1)+min); //we used mod to get a random number smaller than max-min then we add the min(the interval (min,max));
}
}


int sumArray(int T[], int n){
	int sum=0,i; 
	for(i=0;i<n;i++){
		sum+=T[i];
	}
	return (sum);
}



float averageArray(int T[], int n){
     	long sum=0;
		 int i;
		 if(n>0) {
	
	for(i=0;i<n;i++){
		sum+=T[i];
	}
	
	return (float)sum / n;
		 }
  return 0;
}



int maxArray(int T[], int n){
	int i;  
	if (n <= 0) return 0;  
	int max = T[0];
	for ( i=1;i<n;i++){
		if (T[i] >= max )
		max=T[i];
	}
	return max  ;
}




int minArray(int T[], int n){
	int i; 
	if (n <= 0) return 0;  
	int min = T[0];
	for ( i=1;i<n;i++){
		if (T[i] <= min )
		min = T[i];
	}
	return min  ;
}





void intswap(int *a, int *b){
	int temp;
	temp=*a;  
	*a=*b; 
	*b=temp;
}



void sortAscending(int T[], int n) {
    int i, j;
    for (i = 0; i < n - 1; i++) {           
        for (j = 0; j < n - 1 - i; j++) {   
            if (T[j] > T[j + 1]) {
                intswap(&T[j], &T[j + 1]);    
            }
        }
    }
}



void displayMatrix(struct Matrix M) {
    int i, j;
    for(i = 0; i < M.maxlines; i++) {
        for(j = 0; j < M.maxrows; j++) {
            printf("%d ", M.data[i][j]);
        }
        printf("\n");
    }
}




void addMatrices(struct Matrix A ,struct Matrix B, struct Matrix *C){
	int i,j;
	// to use this procedure we mast know that A and B have the same (Maxlines and maxrows)
	C->maxlines=A.maxlines;
	C->maxrows=A.maxrows;
for(j=0;j<A.maxlines;j++){
	for(i=0;i<A.maxrows;i++){
		C->data[j][i] = A.data[j][i] + B.data[j][i];
	}
}

	}



void multiplyMatrices(struct Matrix A, struct Matrix B, struct Matrix *C){
    int i, j, k;

    C->maxlines = A.maxlines;
    C->maxrows  = B.maxrows;

    for (i = 0; i < C->maxlines; i++) {
        for (j = 0; j < C->maxrows; j++) {
            C->data[i][j] = 0;
            for (k = 0; k < A.maxrows; k++) {
                C->data[i][j] += A.data[i][k] * B.data[k][j];
            }
        }
    }
}	
	
	
	
void transposeMatrix(struct Matrix A, struct Matrix *T){
    int i, j;

    T->maxlines = A.maxrows;
    T->maxrows  = A.maxlines;

    for (i = 0; i < A.maxlines; i++) {
        for (j = 0; j < A.maxrows; j++) {
            T->data[j][i] = A.data[i][j];
        }
    }
}





int determinant2x2(int A[2][2]){
	

	return (A[0][0] * A[1][1]	-    A[1][0] * A[0][1]);
	 
}


bool isSymmetric(struct Matrix M){
	int i,j;
	
	if (M.maxlines != M.maxrows) 
	    return false ;
	    else {
	    	for(i=0;i<M.maxlines;i++){
	    		for(j=0;j<M.maxrows;j++){
	    			if( M.data[i][j] != M.data[j][i])
	    			return false; 
				}
			}
		}
  return true; 		
}



bool isIdentity(struct Matrix M){
	int i,j; 
	
	if (M.maxlines != M.maxrows) 
	    return false ;
	    
    for(i=0;i<M.maxlines;i++){
	    		for(j=0;j<M.maxrows;j++){
	    			if( i == j){
	    				if(M.data[i][j] != 1 )
	    				   return false ; 
	    			}
	    			if(i != j) {
	    			    	if( M.data[i][j] != 0)
	    			    	return false ;
						}
					
				}
			}
			return true; 
		}
	    
	    
	    
	    
	    
	    
	    
	    
