/*RollNum And Name: EE23B038 LALITH AKAsh M
Date: 23rd September 2023
Version: 1
Building Required Roads Out Of Given Number Of Realms And Given Set Of Requested Roads Using Weighted Quick Union.
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
int main(int argc, char* argv[]){
           clock_t time;                                                          
           time=clock();                                                                                             //Stores Initial Time
           FILE* FileInputPtr;
           FILE* FileOutPutPtr;
           int FirstValue;
           int SecondValue;
           int x;
           int y;
           int a;
           int b;
           FileInputPtr=fopen(argv[1],"r");                                                                          //Opening Input FIle
           FileOutPutPtr=fopen("ee23b038_quiz2_q4.txt","w");                                                         //Opening File To Write OutPut
           fscanf(FileInputPtr,"%d %d", &FirstValue, &SecondValue);
           int* Realms=(int*)malloc((FirstValue)*sizeof(int));                                                       //Allocating Memory To Store Weight/Root Of Realms. If The Value Corresponding To A Realm Is Positive, It Represents The Weight Is It's Negative.
           x=FirstValue;
           y=SecondValue;
           for (int j=0;j<x;j+=1){
                      Realms[j]=-1;                                                                                   //Setting Weight Of Realm As -1. 
           }
           for (int i=0;i<y;i+=1){
                      fscanf(FileInputPtr,"%d %d", &FirstValue, &SecondValue);
                      a=FirstValue;
                      b=SecondValue;
                      while (Realms[a]>0){
                                  a=Realms[a];
                      } 
                      while (Realms[b]>0){
                                  b=Realms[b];
                      }
                      if (a==b){                                                                                      //The Variables a and b Store The Realm Of Which Realm 1 And Realm 2 Are Roots. If They Are Equal, They Are Connected. So 0 Is Entered Into The OutPut File                         
                                  fprintf(FileOutPutPtr,"%d",0);
                      }
                      else{                                          
                                  int temp=Realms[a]+Realms[b];                                                        //Realms[a] Gives The Weight Of a (Since a Is At The Top, It Doesn't Reference To Another Realm. It Contains The Weight). Temp Contains Combined Weight After Building Weight Between Realms
                                  if (Realms[a]>Realms[b]){
                                            Realms[a]=b;
                                            Realms[b]=temp;
                                  }
                                  else{
                                            Realms[b]=a;
                                            Realms[a]=temp;
                                  }
                                  fprintf(FileOutPutPtr,"%d",1);                                                        //After Building Roads, Enter 1 Into The OutPut File
                      }
          }
          fclose(FileInputPtr);
          fprintf(FileOutPutPtr,"\n");
          time=clock()-time;                                                                                            //Stores Final Time
          fprintf(FileOutPutPtr,"%d ms",(int)time/1000);                                                                 //Printing Time Taken For Execution Into OutPut FIle
          fclose(FileOutPutPtr);
          free(Realms);
          return 0;
}

