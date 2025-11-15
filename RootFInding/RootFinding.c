/*RollNum And Name: EE23B038 LALITH AKAsh M
Date: 1st September 2023
Version: 1
Description: To Find The Roots Of A Given Polynomial Using Bisection And FalsePosition Methods
Aim:
    1.Graphically (learn to use gnuplot)
    2.Use bisection with epsilon =10% and xl = 0.5, xu = 1.0
    3.Repeat with the false position method with epsilon = 0.2%
Input: ./<OutPut File> <1 or 2> (1 for Bisection, 2 for FalsePosition)
*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
float f(float x);
float fp(float y, float z);
int main(int argc, char* argv[]){

        float Values[]={0.50,1.00,1.00};                                         //This Is An Array Initially Containing [xl,xu,xu]
        float Mean;
        float FP;
        float e=100;                                                             //Epsilon 
        if (atoi(argv[1]) == 1){
        	//Bisection
        	while (e>10){
                     	Mean = (Values[0]+Values[1])/2;                          //To Calculate The Mean 
                     
                     
                     	if (f(Mean)*f(Values[0])<0){                             //If The Product Of Functional Value Of Zeroeth Index Of And Mean Values Is Negative, The First Index Is Updated To The New Value
                                	Values[1]=Mean;                          
                            
                       	}
                     	else if (f(Mean)*f(Values[1])<0){                         //If The Product Of Functional Value Of First Index Of And Mean Values Is Negative, The Zeroeth Index Is Updated To The First Index And The First Index Is Updated To The Mean Value
                                	Values[0]=Values[1];
                                	Values[1]=Mean;
                       	}
                      	e = (Values[2]-Values[1])*100/Values[1];
                      	Values[2]=Mean;                                           //The Mean Gets Updated To The Second Index Which Is Used To Calculate New Epsilon. Note That Second Index Initially Contains A Buffer Value, Then It Takes The Mean Value Of The Previous Iteration                
                       
        	}
        
        	printf("%f\n", (Values[2]+Values[1])/2);
        }
        //FalsePostion 
        else if (atoi(argv[1]) ==2){
        	while (e>0.2){
                     	FP = fp(Values[0],Values[1]);                            //To Calculate False Position
                     	if (f(FP)*f(Values[0])<0){                               //If The Product Of Functional Value Of Zeroeth Index Of And False Position Values Is Negative, The First Index Is Updated To The New Value
                                	Values[1]=FP;
                            
                       	}
                     	else if (f(FP)*f(Values[1])<0){                          //If The Product Of Functional Value Of First Index Of And False Position Values Is Negative, The Zeroeth Index Is Updated To The First Index And The First Index Is Updated To The False Position Value
                                	Values[0]=Values[1];
                                	Values[1]=FP;
                       	}
                      
                      	e = (Values[2]-Values[1])*100/Values[1];
                      	Values[2]=FP;                                           //The False Position Value Gets Updated To The Second Index Which Is Used To Calculate New Epsilon. Note That Second Index Initially Contains A Buffer Value, Then It Takes The False Position Value Of The Previous Iteration      
                       
        	}
        
        	printf("%f\n", (Values[1]+Values[2])/2);
        }	
        return 0;
}
float f(float x){

          return -25+82*x+-90*pow(x,2)+44*pow(x,3)-8*pow(x,4)+0.7*pow(x,5);
}    
float fp(float y, float z){
          return z-(f(z)*(y-z)/(f(y)-f(z)));
}
