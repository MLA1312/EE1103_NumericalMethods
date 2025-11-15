/*RollNum And Name: EE23B038 LALITH AKAsh M
Date: 23rd September 2023
Version: 1
Building Required Roads Out Of Given Number Of Realms And Given Set Of Requested Roads Using Quick Union-Find 
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char* argv[]){
                  int FirstValue;                                                                        
                  int SecondValue;
                  int a;
                  int b;
                  int c;
                  int d;
                  int count;
                  clock_t time;
                  time=clock();                                                                                          //Stores Initial Time
                  FILE* FileInputPtr; 
                  FileInputPtr = fopen(argv[1],"r");                                                                     //Opening Input File
                  fscanf(FileInputPtr, "%d %d", &FirstValue, &SecondValue);
                  a=FirstValue;
                  b=SecondValue;
                  count=0;
                  int* Realms=(int*)malloc(FirstValue*sizeof(int));                                                      //Allocating Memory To Store List Of Realms
                  FILE* FileOutPutPtr;
                  FileOutPutPtr=fopen("ee23b038_quiz2_q1_output.txt","w");                                               //Opening File To Write Output
                  for (int i=0; i<FirstValue; i+=1){                                                                    
                           Realms[i]=i;                                                                                  
                  }
                  for (int j=0; j<b; j+=1){
                           fscanf(FileInputPtr, "%d %d", &FirstValue, &SecondValue);                                     //Reading Realms In Between Which A Road Is Requested
                           c=Realms[FirstValue];
                           d=Realms[SecondValue];
                           for (int k=0; k<a;k+=1){                                                                       
                                   if (c!=d){
                                            if (Realms[k]==d){                                                                 
                                                      Realms[k]=c;                                                       //Changing The Value Of Second Realm To The First Realm
                                                      count+=1;                                                          //Since There Can Be Multiple Realms WIth Same Value As The First Realm, The Count Of Dissimilar Values Is Taken. If Count Is Greater Than Zero, A New Road Is Built And 1 Is Entered Into The Output File. If Count Is Zero, 0 Is Entered 
                                             }
                                    }
                          }
                          if (count>0){
                                   fprintf(FileOutPutPtr,"%d",1);
                                   count=0;
                          }
                          else{
                                   fprintf(FileOutPutPtr,"%d",0);
                          }     
                  }
                  fclose(FileInputPtr);
                  free(Realms);
                  fprintf(FileOutPutPtr,"\n");
                  time=clock()-time;                                                                                        //Stores Final Time
                  fprintf(FileOutPutPtr,"%d ms",(int)time/1000);                                                            //Printing The Time Taken For Execution
                  fclose(FileOutPutPtr);
                  return 0;
}                
