//RollNum And Name: EE23B038 LALITH AKAsh M
//Date: 18th August 2023
//Version: 1
//Description: Finding The Sine Of Argument Passed Using Series Expantion (upto specified number of terms) And Finding Deviation From Actual Value
//Input: <Execution> <Number Of Terms> <Value Whose Sine Is Needed>
//Output: <Sine Value Using Series>, <Error>
//Aim:
    //1. Understand how series truncation causes errors
    //2. Learn to use the math library (include math.h and link the library during compilation)
    //3. Understand the use of data types (int, float, double) and correctly convert between them using ceil() or floor()
    //4. Write and call a function to calculate the factorial of an integer

    


#include <stdio.h>
#include <stdlib.h>
#include <math.h>


int factorial(int input);                                                         //This Function Calculates The Factorial
double exponentiation(int power, double base);                                    //This Function Calculates The Exponent
int main(int argc,char* argv[]){
         int NumberOfTerms = atoi(argv[1]);
         double mysin=0;
         int k=1;
         double Argument = atof(argv[2]);
         
         for (;k<=NumberOfTerms;k+=1){                                            //The For Loop Iterates NumberOfTerms Number Of Times, Adding The kth Term To The mysin Variable Everytime It Iterates
                  mysin=mysin+(exponentiation(k+1, -1)*exponentiation(2*k-1, Argument)/factorial(2*k-1)); //Calculates the kth term
         }
         printf("%.3f",mysin);                                                    //Prints The Calculated Value Till 3 Decimal Places
         printf(",");
         printf("%.3f\n", sin(Argument)-mysin);                                   //Prints The Error Till 3 Decimal Places
         return 0;
}

int factorial(int input){                                                         //Calculates The Factorial Of The Input By Incrementing The Value Of u And Multiplying It To v 
         int u=1;
         int v=1;
         for (;u<=input;u+=1){
               v=v*u;
         }
         return v;
}
double exponentiation(int power, double base){                                      //Calculates The Exponent Of A Given Base
        int i =1;
        double j =1;
        for (; i<= power; i+=1){
                 j *= base;
        }
        return j;
}

