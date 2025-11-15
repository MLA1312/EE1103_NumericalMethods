/*RollNum And Name: EE23B038 LALITH AKAsh M
Date: 27st October 2023
Version: 1
Description: 1.Start with a baseline noisy series of length N with zero mean and standard deviation sigma_n 
             2.Add to it a Lorentzian curve of the form f(x) = 1/(1+25 x^2), with x ranging from -2 to 2.
             3.Fit the data to a Gaussian of the from g(x) = A * exp(-x^2/(2*sigma_g^2))
             4.Plot the goodness of fit R^2 versus sigma_n. Label both axis of the plot.
Inputs: N sigma_n 
Outputs: sigma_n A sigma_g R^2.
*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/*Hardcoding The Function And The Value Of Pi*/
#define f(x) (1/(1+25*x*x))                     
#define Pi 3.1415926536

/*Prototyping*/
double NoiseGenerator(double sn);

int main(int argc, char* argv[]){
               int N=atoi(argv[1]);
               double sigma_n = atof(argv[2]),Rsq,A,sigma_g;
               double* xval=(double*)malloc(N*sizeof(double));
               FILE* fptr1;
               FILE* fptr2;
               FILE* fptr3;
               fptr1=fopen("NoisyLagrangian.txt","w");
               /*Generating Equidistant x Values Between The Limits -2 And 2 And Storiing Correspoding Functional Values With Noise*/
               for (int i=0;i<N;i++){
                              xval[i]=-2+(double)(4*i)/N;
               }
               for (int i=0;i<N;i++){
                              fprintf(fptr1,"%lf %lf\n", xval[i],NoiseGenerator(sigma_n)+f(xval[i]));
               }
               fclose(fptr1);
               /*Opening A gnu File To Store Commands Which Have To Be Run On The Command Line*/
               /*We Code The Gaussian With Variables A and sg (sigma_g). gnuplot Chooses Suitable A and sigma_g Values To Our Given Input And Stores The Values Along With The R Square Value For The Plot In A File Called Data.txt*/
               fptr2=fopen("gnuplotfile.gnu","w");
               fprintf(fptr2,"set fit quiet\n");
               fprintf(fptr2,"mean(x)=m\n");
               fprintf(fptr2,"fit mean(x)'NoisyLagrangian.txt'using 1:2 via m\n");
               fprintf(fptr2,"SST=FIT_WSSR/(FIT_NDF+1)\n");
               fprintf(fptr2,"f(x)=A*exp(-x**2/2*sg**2)\n");
               fprintf(fptr2,"fit f(x) 'NoisyLagrangian.txt' using 1:2 via A,sg\n");
               fprintf(fptr2,"SSE=FIT_WSSR/(FIT_NDF+2)\n");
               fprintf(fptr2,"set print 'Data.txt'\n");
               fprintf(fptr2,"print (SST-SSE)/SST,A,sg\n");
               fprintf(fptr2,"set print\n");
               fclose(fptr2);
               system("gnuplot gnuplotfile.gnu");
               fptr3=fopen("Data.txt","r");
               /*Reading The Contents Of Data.txt And Printing Them*/
               fscanf(fptr3,"%lf %lf %lf",&Rsq,&A,&sigma_g);
               fclose(fptr3);
               printf("%lf %lf %lf %.25lf\n",sigma_n,A,sigma_g,Rsq);
               return 0;
}
/*Generating Normal Noise Using Box-Muller Transformation*/
double NoiseGenerator(double sn){
               double temp1;
               double temp2;
               double result;
               int p=1;
               while(p>0){
	                      temp2=(rand()/((double)RAND_MAX));
	                      if (temp2==0){
	                                    p = 1;
	                      }
                              else{
                                            p = -1;
                              }
              }
              temp1=cos((2.0*(double)Pi)*rand()/((double)RAND_MAX));
              result=sn*sqrt(-2.0*log(temp2))*temp1;
              return result;
}           
