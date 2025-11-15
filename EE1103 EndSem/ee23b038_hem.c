/*
Name: Lalith Akash M
RollNumber:EE23B038
Version: 1.0
Date: 14th November 2023
Description: Finding The Mth Term Of The Hemachandra Sequence Using Recursion
*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/*Prototyping*/
int hem(int n);

/*Main*/
int main(int argc, char* argv[]){        
        int M=atoi(argv[1]);             /*Storing M Value Entered In Command Line*/  
        printf("%d\n",hem(M));
        return 0;
}

/*The Hemachandra function*/
int hem(int n){
        if (n>2){
               return hem(n-1)+hem(n-2); /*The nth Term Is The Sum Of The Previous Two Terms, Which Are Inturn A Sum Of Their Previous To Terms. So Recursion Can Be Used Like This.*/
        }
        if (n==1){
               return 0;                 /*hem(1) is 0*/
        }
        if (n==2){
               return 1;                 /*hem(2) is 1*/
        }
}
