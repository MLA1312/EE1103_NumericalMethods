/*RollNum And Name: EE23B038 LALITH AKAsh M
Date: 3rd November 2023
Version: 1
Description: 
            Switching of a magnetic particle is commonly used in data storage.
            The switching dynamics are typically described by the Landau-Lifshitz-Gilbert Equation (LLGE).
            For a spherical particle, the switching can be simplified using polar coordinates.
            Use equations (8) and (18),  from Mallinson's paper, to solve for the trajectory theta(t) and phi(t) for  M.

            Start with small angle theta_start with respect to z, and apply a field along -z
            For the same timestep delta_t, use Euler, Heun and RK45 to estimate theta(t) and phi(t)
            Assume H >> Hk so you can ignore Hk, and alpha < 0.2.
            Stop your simulation when theta > theta_stop
            Assuming RK45 is the most accurate, calculate the R^2 error for Euler and Heun methods
Inputs: theta_start, theta_stop, alpha, delta_t
Outputs: alpha, delta_t, R^2_Euler, R^2 Heun
*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/*Hardcoding the ODEs*/
#define g (17.6*pow(10,10))
#define H (pow(10,-10))
#define theta_dot(g,alpha,H,theta) (g*alpha*H*sin(theta)/(alpha*alpha+1))    //The Derivative Has Been Written As f(x,y)
#define phi_dot(g,alpha,H,theta) (theta_dot(g,alpha,H,theta)/(alpha*sin(theta)))

/*prototyping*/
int Euler(double theta_start, double theta_stop, double delta_t, double alpha);
int Heun(double theta_start, double theta_stop, double delta_t, double alpha);
int RK45(double theta_start, double theta_stop, double delta_t, double alpha);


int main(int argc, char* argv[]){
         /*Defining The Required Variables*/
         double theta_start=atof(argv[1]);
         double theta_stop=atof(argv[2]);
         double alpha=atof(argv[3]);                                               
         double delta_t=atof(argv[4]);
         double EulerMean, HeunMean;
         double SSTE,SSTH,SSRE,SSRH,R2E,R2H;
         int Arr[3];
         /*Integrating Using The Methods And Storing The Number Of Iterations*/
         Arr[0]=Euler(theta_start,theta_stop,delta_t, alpha);  
         Arr[1]=Heun(theta_start,theta_stop,delta_t, alpha);
         Arr[2]=RK45(theta_start,theta_stop,delta_t, alpha);
         /*Finding Which Method Took Least Number Of Iterations*/
         int min=Arr[0];
         for (int i=1;i<3;i++){
                   if (Arr[i]<min){
                                   min=Arr[i];
                   }
         }
         /*Initializing Arrays To Store Theta Values Of The Different Methods*/
         double* EulerTheta=(double*)malloc(min*sizeof(double));
         double* HeunTheta=(double*)malloc(min*sizeof(double));
         double* RK45Theta=(double*)malloc(min*sizeof(double));
         /*Opening Files In Which Theta Values Are Stored And Reading Them To Store Theta Values*/
         FILE *fptr1,*fptr2,*fptr3;
         fptr1=fopen("EulerODE.txt","r");
         fptr2=fopen("HeunODE.txt","r");
         fptr3=fopen("RK45ODE.txt","r");
         for (int i=0;i<min;i++){
                   fscanf(fptr1,"%lf",&EulerTheta[i]);
                   fscanf(fptr2,"%lf",&HeunTheta[i]);
                   fscanf(fptr3,"%lf",&RK45Theta[i]);
         }
         fclose(fptr1);
         fclose(fptr2);
         fclose(fptr3);
         /*Calculating Mean Values Of Theta For Euler And Heun Methods*/
         for (int i=0;i<min;i++){
                   EulerMean+=EulerTheta[i]/min;
                   HeunMean+=HeunTheta[i]/min;
         }
         /*Calculating The Sum Of Residuals Squared And Total Sum Of Squares For Euler And Heun Methods*/
         for (int i=0;i<min;i++){
                   SSRE+=(EulerTheta[i]-RK45Theta[i])*(EulerTheta[i]-RK45Theta[i]);
                   SSRH+=(HeunTheta[i]-RK45Theta[i])*(HeunTheta[i]-RK45Theta[i]);
                   SSTE+=(EulerTheta[i]-EulerMean)*(EulerTheta[i]-EulerMean);
                   SSTH+=(HeunTheta[i]-HeunMean)*(HeunTheta[i]-HeunMean);
        }
        /*Calculating R Squared*/
        R2E=1-(SSRE/SSTE);
        R2H=1-(SSRH/SSTH);
        printf("%lf %lf %lf %lf\n", alpha, delta_t, R2E,R2H);
        return 0;
                                                          
}

/*The Function To Solve Using Euler Method*/
int Euler(double theta_start, double theta_stop, double delta_t, double alpha){
         double t=0;
         double phi=-M_PI;
         double theta;
         int m=0;
         FILE* fptr;
         fptr=fopen("EulerODE.txt","w");
         /*Calculating Theta Values Using {yi+1=yi+f(x,y)*(xi+1-xi)} And Storing The Theta Value Along With x,y,z Into A File*/
         /*The Loop Ends When Theta Exceeds theta_stop*/
         while(1){
                   theta=theta_start;
                   theta_start=theta_start+theta_dot(g,alpha,H,theta)*delta_t;
                   phi=phi+phi_dot(g,alpha,H,theta)*delta_t;
                   t=t+delta_t;
                   if (phi>M_PI){
                                   phi=-M_PI;
                   } 
                   if (theta_start>=theta_stop){
                                   break;
                   }
                   fprintf(fptr,"%lf %lf %lf %lf\n", theta_start,sin(theta_start)*cos(phi), sin(theta_start)*sin(phi), cos(theta_start));
                   m++;
        }   
        fclose(fptr);
        return m;          
}

/*The Function To Solve Using Heun Method*/
int Heun(double theta_start, double theta_stop, double delta_t, double alpha){
         double t=0;
         double phi=-M_PI;
         double theta, theta_mid;
         int m=0;
         FILE* fptr;
         fptr=fopen("HeunODE.txt","w");
         /*Calculating The Theta Values Using Heun Method And Storing The Theta Values Along With x,y,z Into A File*/
         /*The Loop Ends When Theta Exceeds theta_stop*/
         while(1){
                   theta=theta_start;
                   theta_mid=theta_start+theta_dot(g,alpha,H,theta)*delta_t;
                   theta_start=theta_start+(theta_dot(g,alpha,H,theta_mid)+theta_dot(g,alpha,H,theta))*delta_t*0.5;
                   phi=phi+phi_dot(g,alpha,H,theta_mid)*delta_t;
                   t=t+delta_t;
                   if (phi>M_PI){
                                   phi=-M_PI;
                   } 
                   if (theta_start>=theta_stop){
                                   break;
                   }
                   fprintf(fptr,"%lf %lf %lf %lf\n", theta_start, sin(theta_start)*cos(phi), sin(theta_start)*sin(phi), cos(theta_start));
                   m++;
        }   
        fclose(fptr);
        return m;          
}

/*The Function To Solve Using RK45 Method*/
int RK45(double theta_start, double theta_stop, double delta_t, double alpha){
         double t=0;
         double phi=-M_PI;
         double k1,k2,k3,k4;
         double theta;
         int m=0;
         FILE* fptr;
         fptr=fopen("RK45ODE.txt","w");
         /*Calculating The Theta Values Using RK45 Method And Storing The Theta Values Along With x,y,z Into A File*/
         /*In RK45, {yi+1=yi+v(x,y)*(xi+1-xi)}*/
         /*{v(x,y)=(k1+2k2+2k3+k4)/6}  k1,k2,k3,k4 Have Been Defined In Lines 146,147,148 And 149*/
         /*The Loop Ends When Theta Exceeds theta_stop*/
         while(1){ 
                   theta=theta_start;
                   k1=theta_dot(g,alpha,H,theta_start);
                   k2=theta_dot(g,alpha,H,theta_start+k1*delta_t*0.5);
                   k3=theta_dot(g,alpha,H,theta_start+k2*delta_t*0.5);
                   k4=theta_dot(g,alpha,H,theta_start+k3*delta_t);
                   theta_start=theta_start+((k1+2*k2+2*k3+k4)*delta_t)/6.0;
                   phi=phi+(phi_dot(g,alpha,H,theta)*delta_t);
                   t=t+delta_t;
                   if (phi>M_PI){
                                   phi=-M_PI;
                   } 
                   if (theta_start>=theta_stop){
                                   break;
                   }
                   fprintf(fptr,"%lf %lf %lf %lf\n", theta_start, sin(theta_start)*cos(phi), sin(theta_start)*sin(phi), cos(theta_start));
                   m++;
        }   
        fclose(fptr);
        return m;          
}

