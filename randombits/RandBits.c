/*RollNum And Name: EE23B038 LALITH AKAsh M
Date: 25th August 2023
Version: 1
Description: Use The Functions In The Math Library To Generate A Sequence Of N Random Bits In The Output File randbits.txt
Aim: Write a main program which will use flags -n -s -t and -h. The program can be called with one or more flags

    Take N as input on command line with the "-n" flag
    Take the seed as input with the "-s" flag
    Dynamically set the seed to the current time using if the program is called with the "-t" flag
    Compare the Hamming distance between two input bit stream files  when using the -h flag.
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <getopt.h>
#include <string.h>
int main(int argc, char** argv){
       int flag;
       int i=0;
       int N;
       int S=0;
       int flagn=0,flags=0, flagt=0;
       int *fn=&flagn,*fs=&flags, *ft=&flagt;
       while ((flag = getopt(argc, argv, "nsth")) != -1){                                           //When A Flag Is Given, It's Respective Flag Variable Changes to 1 (Except -h)
           switch (flag){
               case 'n':
                      *fn=1;
                      N = atoi(argv[optind]);                                                       //optind Takes The Next Argument Passed In Command Line
                      break;
               case 's':
                      *fs = 1;
                      S = atoi(argv[optind]);
                      break;
               case 't':
                      *ft = 1;
                      break;
               case 'h':                                                                            //When -h Flag Is GIven, The FIles Passed Are Opened, Read Character By Character And Compared Until End Of Either Files Is Reached
                      int count =0;
                      FILE *fptr1;
                      fptr1 = fopen(argv[optind],"r");
                      FILE *fptr2;
                      fptr2 = fopen(argv[optind+1],"r");
                      while(1){
                                 int u,v;
                                 u=fgetc(fptr1);
                                 v=fgetc(fptr2);
                                 if (u==EOF){
					 break;
			         }
			         if (v==EOF){
			                 break;
			         }
				 else if(u!=v){
					 count+=1;
			         }
	              }
	              printf("The Hamming Distance is %d\n", count);
                      break;
                      
               default:
                      printf("Error");
           }
       }
       if (flagt==1){                                                                              //Based On The Updated Flags, The Required Functions Are Carried Out In The Given Order
            srand(time(NULL));
       }
       else if (flags==1){
            srand(S);
       }
       FILE *fptr;
       fptr = fopen("randombits.txt","w");                                                        //Writing Contents Into The File randombits.txt
       if (flagn==1){
            for (;i<N;i+=1){
                    fprintf(fptr,"%d", rand()%2);
            }
       }
       fclose(fptr);
      return 0;
}
