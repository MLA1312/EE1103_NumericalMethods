/*
Name: Lalith Akash M
RollNumber: EE23B038
Version: 1
Date: 14th November 2023
Description: To plot the Hemachandra/Fibonacci Spiral 
*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/*Defining Pi*/
#define PI (3.14159)
int main(){
      /*Setting (x0,y0) as origin*/
      int x0=0;
      int y0=0;
      int r0=1;
      FILE* fptr= fopen("ee23b038_dummyfile.txt", "a");
      unsigned int a=1;
      unsigned int b=1;
      /*Storing x and y values into a file. (x,y) are the coordinates of the spiral.*/
      for (int i=0; i<100;i++){
                  double x;
                  double y;
                  unsigned int c=a;
                  double r=r0*a/b;
                  double theta=(2*PI*a)/b;
                  x=x0+r*cos(theta);
                  y=y0+r*sin(theta);
                  if (theta>0){
                         fprintf(fptr,"%lf %lf\n",x ,y);
                  }
                  a=a+b;
                  b=c;
      }
      return 0;
}
      
