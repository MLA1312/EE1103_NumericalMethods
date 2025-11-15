/*RollNum And Name: EE23B038 LALITH AKAsh M
Date: 13th October 2023
Version: 1
Aim:Convert the pseudocode for Gaussian Elimination, Pivoting and Substitution from Numerical Methods By Chapra into C-code
    Read the system of equations from a file (the file will contain N rows and N+1 columns)
    Using Gaussian elimination, solve the system of equations

    Inputs: filename N
    Outputs: N values of x 
    Submit: rollnum_GaussianElimination.c

*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>


void main(int argc, char* argv[]){
          FILE* fptr;
          int i=0;
          int j=0;
          int k=0;
          int p=0;
          int q=0;
          int r=0;
          int t=0;
          int u=0;
          int N=atoi(argv[2]);
          double big=0;
          double sum=0;
          double dummy=0;
          double factor=0;
          double AugmentedMatrix[N][N+1];
          double Largest[N];
          double Values[N];
          fptr=fopen(argv[1],"r");
          /* Reading the values from a file */
          for (;i<N;i++){
                    for (;j<(N+1);j++){
                              if (j!=N){
                                          fscanf(fptr,"%lf ", &AugmentedMatrix[i][j]);
                              }
                              else{
                                          fscanf(fptr,"%lf\n", &AugmentedMatrix[i][j]);
                              }
                    }
                    j=0;
         }
         i=0;
         j=1;
         
         /*Finding the largest value for normalization*/
         for (;i<N;i++){
                    Largest[i]=fabs(AugmentedMatrix[i][1]);
                    for (;j<N;j++){
                              if (fabs(AugmentedMatrix[i][j])>Largest[i]){
                                           Largest[i]=AugmentedMatrix[i][j];
                              }
                    }
                    j=1;
         }
         /*Carrying out matrix transformations (including partial pivoting), forward elimination and back substition */
         for (;k<(N-1);k++){
                    p=k;
                    big=fabs(AugmentedMatrix[k][k]/Largest[k]);
                    /*Pivoting*/
                    for (q=(k+1);q<N;q++){
                               dummy=fabs(AugmentedMatrix[q][k]/Largest[q]);
                               if (dummy>big){
                                           big=dummy;
                                           p=q;
                               }
                    }
                    q=k;
                    if (p!=k){
                               for (;q<(N+1);q++){
                                           dummy=AugmentedMatrix[p][q];
                                           AugmentedMatrix[p][q]=AugmentedMatrix[k][q];
                                           AugmentedMatrix[k][q]=dummy;
                                }
                                dummy=Largest[p];
                                Largest[p]=Largest[k];
                                Largest[k]=dummy;
                    }
                    /*ELiminating and reducing rows (that is, number of equations)*/
                    for (r=(k+1);r<N;r++){
                                factor=AugmentedMatrix[r][k]/AugmentedMatrix[k][k];
                                for (int s=k+1;s<(N+1);s++){
                                           AugmentedMatrix[r][s]=AugmentedMatrix[r][s]-factor*AugmentedMatrix[k][s];
                                 }
                    }
        }
        /*Back substitution*/
        Values[N-1]=AugmentedMatrix[N-1][N]/AugmentedMatrix[N-1][N-1];
                    for (t=N-2;t>=0;t-=1){
                                 sum=0;
                                 for (u=t+1;u<N;u++){
                                           sum+=AugmentedMatrix[t][u]*Values[u];
                                 }
                                 Values[t]=(AugmentedMatrix[t][N]-sum)/AugmentedMatrix[t][t];
                    }
                    for (int v=0;v<N;v++){
                                 printf("%lf ",Values[v]);
                    }
}
                                 
                         
         
                           
         
