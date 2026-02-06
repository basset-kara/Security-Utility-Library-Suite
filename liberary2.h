#ifndef LIBERARY2_H
#define LIBERARY2_H

#include <stdbool.h>

#define MAX_SIZE 100

// Matrix structure
struct Matrix {
    int maxlines;
    int maxrows;
    int data[MAX_SIZE][MAX_SIZE];
};

// Mathematical functions
bool isEven(int n);
bool isPrime(int n);
int gcd(int A, int B);
int lcm(int a, int b);
int modExp(int base, int exp, int mod);
int factorial(int n);
int sumDigits(int n);
int reverseNumber(int n);
bool isPalindromeNumber(int n);
int sumDivisors(int n);
bool isPerfectNumber(int n);
bool isArmstrong(int n);
int randomNumber(int min, int max);

// Array functions
int sumArray(int T[], int n);
float averageArray(int T[], int n);
int maxArray(int T[], int n);
int minArray(int T[], int n);
void intswap(int *a, int *b);
void sortAscending(int T[], int n);

// Matrix functions
void displayMatrix(struct Matrix M);
void addMatrices(struct Matrix A, struct Matrix B, struct Matrix *C);
void multiplyMatrices(struct Matrix A, struct Matrix B, struct Matrix *C);
void transposeMatrix(struct Matrix A, struct Matrix *T);
int determinant2x2(int A[2][2]);
bool isSymmetric(struct Matrix M);
bool isIdentity(struct Matrix M);

#endif
