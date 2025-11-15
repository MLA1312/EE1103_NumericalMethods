/*RollNum And Name: EE23B038 LALITH AKAsh M
Date: 8th September 2023
Version: 1
Aim: The logistic map is a discrete time demographic model written as x[n+1] = r x[n] (1-x[n])

    Iterate the equation for the parameter range r = [0,4] with x between 0 and 1.
    Save the data as two columns (r,x), plot it (gnuplot is efficient) to generate the bifurcation plot


*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(int argc, char* argv[]){                                                     //Takes Input From COmmand Line
         int i=1;
         float xi=0.7;                                                                //Initial x value
         float xo;
         float r=0;
         while (r<4){                                                                 //Checks if r<4
                    for(;i<atof(argv[1]);i+=1){
                 xo=xi;
                 xi=r*xi*(1-xi);                                                      //Formula of the logistic map
                 FILE* fptr;
                 float error = fabs(xi-xo)*100/xi;                                    //Checks for error
                 fptr=fopen("ABC.txt","a+");                                          //Inputs the values into a file
                 fprintf(fptr,"%f %f\n",r,xo);                                
                 fclose(fptr);
                 }
                 i=1;
                 r=r+atof(argv[2]);
          }
          
          return 0;
}


 


                                              
