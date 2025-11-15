/*ROLL NUMBER : EE23B038
NAME : LALITH AKASH M
VERSION :1.0
AIM :Understand the working of the different types of linked lists
    Singly linked
    Doubly linked
    Circular
and implement each of them using structures. Understand how to travers, add and delete items in the list by working through the practice problems here
Read from a data file (argv[1]) of integers into a linked list and print out the integers using quick sort of the list
DESCRIPTION : The program recieves the name of the data file containing numbers as input and stores the numbers in a linked list.
              Then , it prints out the sorted list using the quicksort algorithm.
INPUT : Name of the text file.
OUTPUT : Sorted list of numbers.                             
*/

#include <stdio.h>
#include <stdlib.h>

struct node{
    int number;
    struct node *next;
};    
void quick_sort();
int main(int argc, char *argv[]){
    struct node *head,*newnode,*temp;
    head = 0;
    FILE* ptr = fopen(argv[1],"r");
    char str[25];
    while(fgets(str,25,ptr)!=0){
         newnode =(struct node *)malloc(sizeof(struct node));           //dynamic memory allocation for the node//
         newnode->number = atoi(str);
         if (head == 0){
            head=temp=newnode;
         }   
         else {
            temp->next=newnode;
            temp = newnode;
         }   
    }
    fclose(ptr);     
    struct node* tail;                                                  // defining a variable for the address of the last node of the linked list//
    tail = temp;
    quick_sort(head,tail);
    
    temp = head;
    while (temp!=0){
         printf("%d\n",temp->number);                                   //iterating the linked list to print out the elements  of the sorted linked list//
         temp=temp->next;
    }     
         
         
        
    return 0;        
}         

                                                                        /* Defining the partition function to split the linked list about the chosen pivot element*/
                                                                        /* It returns a pointer which is further used to partition the parts of the previous partition operation recursively*/
         
struct node* partition(struct node* start , struct node* end){
     if (start ==end || start==NULL || end==NULL){                      //If the partitoned set reduces to one element, it means that the linked list is already sorted //
        return start;        
     }  
     struct node* prevpivot=start;                                      // the start pointer traverses through linked list// 
     struct node* current = start;                                      // the current pointer is used to point the node behimnd the start pointer//
     int pivot = end->number; 
     while (start !=end){
           if (start->number<pivot){
              prevpivot = current;
              /* swapping the elements*/ 
              int temp = current->number;                        
              current->number=start->number;
              start->number= temp;
              current = current->next;
           }
           start=start->next;
      }
      int temp = current->number;
      current->number = pivot;                                            // swapping the pivot element with the element greater than that of pivot //
      end->number = temp;
      return prevpivot;
}
                                                                          // Defining a void function which is called recursively , but with different starting and ending pointers //
void quick_sort(struct node* start, struct node* end){
     if (start == end){
         return ;
     }
     struct node* prevpivot = partition(start,end);
     quick_sort(start,prevpivot);
     if (prevpivot!=NULL && prevpivot == start){                          // if the pointer returned from the partition function is equal to that starting pointer , then the elements after this node need to be sorted// 
        quick_sort(prevpivot->next,end);
     }   
     
     else if(prevpivot != NULL && prevpivot->next!=NULL){       
            quick_sort(prevpivot->next->next,end);                        //the node next to 'prevpivot' would be the pivot, so we access the node next to the pivot//
     }
}               
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
              
            
           
           
           
           
           
           
           
           
           
           
           
           
           
           
           
           
           
           
           
           
           
           
           
           
           
           
           
                     
