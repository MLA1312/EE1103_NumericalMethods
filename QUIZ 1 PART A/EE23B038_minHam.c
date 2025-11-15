/*RollNum And Name: EE23B038 LALITH AKAsh M
Date: 14th September 2023
Version: 1
Description: Quiz 1
Aim: Submit a c-program as rollnum_maxHam.c that

    Is properly commented, both header and within the code
    Take as argv input four integers: N Nseed M Mseed [Expect to have e.g. M=100 and N=10000]
    Check  that M < N, and M and N are integers, else print an error and stop. 
    Allocate memory for N and M integers, refer to them as nbits and mbits
    Use Nseed and Mseed to create N and M random binary bits, respectively, store as nbits and mbits.
    Write these bits, separated by a space, into Nfile.dat and Mfile.dat
    Use pointers to address the locations of the allocated memory. 
    Start with the first M bits of nbits, and find the Hamming distance between mbits and M bits of nbits
    Increment the pointers appropriately, and find the maximum Hamming distance of mbits within nbits.
    Only print two integers as your output: 
        location_of_maximum maximum_Hamming_distance

Through this quiz, you are demonstrating the following learning outcomes

    Good coding practices, with proper comments (header and in the body of the code)
    The use of command line inputs argc, argv and checking for errors in input
    Generating and using random integers
    Writing to a file
    Use of pointers
*/    
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]){                                                    //For Command Line Arguments
          int N=atoi(argv[1]);
          int Nseed=atoi(argv[2]);
          int M=atoi(argv[3]);
          int Mseed=atoi(argv[4]);
          if (N<M){
               exit(0);
          }
          int* nbits=(int*)malloc(N*sizeof(int));                                    //Memory Allocation Of N
          int* mbits=(int*)malloc(M*sizeof(int));                                    //Memory Allocation Of M
          srand(Nseed);
          for (int i=0;i<N;i+=1){
                      
                      nbits[i]=(rand()%2);                                           //Storing Random Bits into N
          }
          srand(Mseed);
          for (int j=0;j<M;j+=1){
                      
                      mbits[j]=(rand()%2);                                           //Storing Random Bits into M
           }
           FILE* fptr1;
           fptr1=fopen("Nfile.dat","w");
           for (int k=0;k<N;k+=1){
                      fprintf(fptr1,"%d ",nbits[k]);                                 //Writing Into Nfile.dat
           }
           fclose(fptr1);
           FILE* fptr2;
           fptr2=fopen("Mfile.dat","w");
           for (int l=0;l<M;l+=1){
                      fprintf(fptr2,"%d ",mbits[l]);                                  //Writing Into Mfile.dat
           }
           fclose(fptr2);
           int* HammingDist=malloc((N-M+1)*sizeof(int));                              //For Storing All Hamming Distances   
           int count=0;
           for (int p=0;p<(N-M+1);p+=1){
                       for (int q=0;q<M;q+=1){
                                  if (nbits[p+q]!=mbits[q]){
                                              count+=1;
                                  }
                       }
                       HammingDist[p]=count;
                       count=0;                                        
           }
           int value=M;
           int pos;
           for (int r=0;r<(N-M+1);r+=1){                                                //Finding The Minimum Hamming Distance
                        if (HammingDist[r]<value){
                                  value=HammingDist[r];
                                  pos=r;
                         }
           }
           
           printf("%d %d",pos,value);
           return 0;
}
                 
                                     
                        
