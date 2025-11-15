/*RollNum And Name: EE23B038 LALITH AKAsh M
Date: 23rd September 2023
Version: 1
Building Required Roads Out Of Given Number Of Realms And Given Set Of Requested Roads Using Weighted Quick Union And Structures.
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct node{                                                                                                 //Defining The Structure
        int value;
        int weight;
        struct node* up;
};

int main(int argc, char* argv[]){
        clock_t time;
        time=clock();                                                                                        //Stores Initial Time
        FILE* FileInputPtr;
        FILE* FileOutPutPtr;
        FileInputPtr=fopen(argv[1],"r");                                                                     //Opening Input FIle
        FileOutPutPtr=fopen("ee23b038_quiz2_q3.txt", "w");                                                   //Opening File To Write OutPut
        int FirstValue;
        int SecondValue;
        int x;
        fscanf(FileInputPtr,"%d %d",&FirstValue,&SecondValue);                                               //Reading Values From The Input FIle
        struct node* Set[FirstValue];                                                                        //Creating An Array To Store Pointers To All Structures
        for (int i=0;i<FirstValue;i+=1){
                struct node* newnode=(struct node*)malloc(sizeof(struct node));                              //Creating A Node For Every Realm,, Which Stores The Weight (Number Of Nodes Attached to It), Realm Number, And The Pointer To The Upper Realm)
                newnode->weight=-1;
                newnode->value=i;
                newnode->up=NULL;
                Set[i]=newnode;
        }
        x=SecondValue;
        for (int j=0;j<x;j+=1){
                fscanf(FileInputPtr,"%d %d",&FirstValue,&SecondValue);
                struct node* a=Set[FirstValue];                                                              //a Stores The Pointer To Realm 1
                struct node* b=Set[SecondValue];                                                             //b Stores The Pointer To Realm 2
                while((a->up)!=NULL){
                          a=a->up;                                                                            
                }
                while((b->up)!=NULL){
                          b=b->up;                                                                            
                }
                if (a==b){                                                                                    //The Variables a And b Now Store The Pointer To Uppermost Realm In The Set In Which Realm 1 is Contained. If They Are Equal, The Realms Are Connected And The Road May Not Be Built
                         fprintf(FileOutPutPtr,"%d",0);
                }
                else{                                                                                          //If The Realms Are Not Connected, Build A Road
                         int temp=(a->weight)+(b->weight);
                         if ((a->weight)>(b->weight)){
                                        a->up=Set[b->value];
                                        b->weight=temp;
                         }
                         else{
                                        b->up=Set[a->value];
                                        a->weight=temp;
                         }
                         fprintf(FileOutPutPtr,"%d",1);
                }
        }
        fclose(FileInputPtr);
        fprintf(FileOutPutPtr,"\n");
        time=clock()-time;                                                                                     //Stores FInal Time
        fprintf(FileOutPutPtr,"%d ms",(int)time/1000);                                                          //Printing The Time Taken For Execution Into Output FIle
        fclose(FileOutPutPtr);
        return 0;
}
        
               
                                       
                          
                
