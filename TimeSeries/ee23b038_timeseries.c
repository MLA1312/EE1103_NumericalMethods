/*
Roll Number: EE23B038
Name: LALITH AKASH M.
Version:1.0
Aim:
Generate normal distributions for noise eps_T, eps_a, n
  Use a randn() or similar function or write a function to implement the Box - Muller transform 
Generate a time series of Lorentzians  s(t) separated by T with width proportional to a
  (a^2/((t-m*T)^2+a^2), where m = 1 to M
  Define a structure for each peak, with its location, amplitude and width as attributes.
Add "normal" noise to the location and the width of each Lorentzian
  a -> a + eps_a
  mT -> mT + eps_T
Add "normal" noise n(t) to the amplitude 
  s(t) + n(t)
Identify the locations of the peaks and estimate
  The average time <T> and the average width <a> and their standard deviations
  Compare it to the values of T and a that you used

Inputs: M [number of peaks]
        T [separation between the Lorentzians]
        a [proportional to the width of the Gaussian/Lorentzian]
        choice [ type of curve to be generated(Gaussian/Lorentzian)]
        PLEASE PERTAIN TO THIS ORDER OF INPUT
Outputs:
        Average of T
        Average of a
        Standard deviation of T
        Standard deviation of a.
        
*/ 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

//defining struct for each peak
struct peak{
	double location,amplitude,width;
};

//prototyping the function names
void weighted_window_filter(double*, double*, int, float, float, char); 
double gaussians(double, double, double, double);
double lorentzians(double, double, double, double);
double normal_rand();


int main(int argc, char** argv) {

    //getting argv inputs		
    double a = atof(argv[3]); 		//Width Of Peaks      
    int    M = atoi(argv[1]); 		//Number Of Peaks 
    double T = atof(argv[2]); 		//Time Interval Between Peaks
    char*  choice = "Lorentzian"; 
    int n=floor(M*T);
    if (argc >= 5) {
        choice = argv[4]; // Use The Provided Choice. The Default Choice Is Lorentzian
    }

    double *t_values = (double *)malloc(n * sizeof(double));            //Array For Storing Time Values
    double *y_values = (double *)malloc(n * sizeof(double));	        //Array For Storing Y Values
    double *smoothedY_values= (double *)malloc(n * sizeof(double));	//Array For Storing Y Values After Applying Filter
    struct peak* peaks = (struct peak*)malloc(M * sizeof(struct peak)); //Pointer For Each Peak.
    double *baseline_noise = (double *)malloc(n * sizeof(double));      // Baseline Noise
    
    //Calculate t_min And t_max Based On M, T, And a (Start And End Values)
    double t_min = -5*a; 	  
    double t_max = M*T + 5*a; 	  
    
    
    //Generating Baseline Noise And Storing To The Array
    for (int i = 0; i < n; i++) {
        t_values[i] = t_min + i*(t_max - t_min)/(n - 1);
        baseline_noise[i] = 0.1*normal_rand()/3;	
    }
    
    double eps_T = 0;
    double eps_a = 0;
    int j=0;
    //Generate The Function Values As Per Choice
    if(strcmp(choice,"Gaussian")==0){			
    	    for (int i = 0; i < n; i++) {
	        if(j==0 && j>T)
	        	j=0;
	        if(j==0){
	    		double eps_T = 0.05*T*normal_rand()/3;	
			double eps_a = 0.05*a*normal_rand()/3;	
		}
		y_values[i] = gaussians(t_values[i] + eps_T, a + eps_a, M, T);
		y_values[i] += baseline_noise[i];	// s(t)+n(t)
	    	j++;
	    }
	    
    	    weighted_window_filter(y_values,smoothedY_values,n,a,T,'L');                        
    }
    else{                                                                            
	   
	    for (int i = 0; i < n; i++) {
	    	if(j==0 && j>T)
	        	j=0;
	        if(j==0){
	    		double eps_T = 0.05*T*normal_rand()/3;	
			double eps_a = 0.05*a*normal_rand()/3;	
		}
		y_values[i] = lorentzians(t_values[i] + eps_T, a + eps_a, M, T);
		y_values[i] += baseline_noise[i];	// s(t)+n(t) , adding normal noise to the function.
		j++;
	    }
    	    weighted_window_filter(y_values,smoothedY_values,n,a,T,'L');
    }
    
    //Finding The Peak
    double sum = 0.0;
    double sumSquared = 0.0;

    for (int i = 0; i < n; i++) {
        sum += smoothedY_values[i];
        sumSquared += smoothedY_values[i] * smoothedY_values[i];
    }

    double mean = sum / n;
    double variance = (sumSquared / n) - (mean * mean);                                 
    double threshold = 5*sqrt(variance)/3;             //defining a threshold value to find the peaks//
    
    
    //Finding The Amplitude And Location Of The Peak
    bool going_up = true;
    int m=0;
    int left_index=0;
    int right_index=0;
    
    //Finding The Filtered Points Just Below And Above Our Threshold Value
    for (int i = 0; i < n; i++){
    	if(going_up){
    		if(smoothedY_values[i]>threshold){
    			left_index = i;
    			going_up=false;
    		}
    	}else{
    		if(smoothedY_values[i]<threshold){
    			right_index=i-1;
    			going_up=true;
    			peaks[m].location = (t_values[right_index]+t_values[left_index])/2;
    			peaks[m].amplitude = smoothedY_values[(int)((right_index+left_index)/2)];
       			m++;
    		}
    	}
    }
    m=0;
    going_up = true;
    
    //Finding The Full Width Half Maximum (FWHM) Using Amplitude
    for (int i = 0; i < n; i++){
    	if(going_up){
    		if(smoothedY_values[i] > (peaks[m].amplitude)/2){
    			left_index = i;
    			going_up=false;
    		}
    	}else{
    		if(smoothedY_values[i] < (peaks[m].amplitude)/2){
    			right_index=i-1;
    			going_up=true;
    			peaks[m].width = ((t_values[right_index]-t_values[left_index]));
    			
    			m++;
    		}
    	}
    }
    
    	m = 0;
	int i = 0;
	
    //Finding The Mean And Std. Deviations For 'a'(FWHM/2) And 'T' Of The Peaks;
    double sum_a=0.0;
    double sum_squared_a=0.0;
    double sum_T=0.0;
    double sum_squared_T=0.0;
    if(strcmp(choice,"Gaussian")==0){
    for(m=0;m<M;m++){
    	sum_a += (peaks[m].width)/(2*pow(2*log(2),0.5));
    	sum_squared_a += pow((peaks[m].width)/(2*pow(2*log(2),0.5)),2);
    	sum_T += peaks[m].location/(m+1);			       //Location Of 'm'th Peak Is At t = m*T (Index Of Array Is (Peak Number-1))
    	sum_squared_T += pow(peaks[m].location/(m+1),2);
    }
    }
    else{
    for(m=0;m<M;m++){
    	sum_a += (peaks[m].width)/2;
    	sum_squared_a += pow((peaks[m].width)/2,2);
    	sum_T += peaks[m].location/(m+1);			     //Location Of 'm'th Peak Is At t = m*T (Index Of Array Is (Peak Number-1))
    	sum_squared_T += pow(peaks[m].location/(m+1),2);
    }
    }
    double mean_a    = sum_a/M;
    double std_dev_a = pow((sum_squared_a/M)-pow(mean_a,2),0.5);
    double mean_T    = sum_T/M;
    double std_dev_T = pow((sum_squared_T/M)-pow(mean_T,2),0.5);
    printf("%.3lf %.3lf %.3lf %.3lf\n", mean_T, mean_a, std_dev_T, std_dev_a);
    
    
    //Freeing Memory
    free(t_values);
    free(y_values);
    free(smoothedY_values);
    return 0;
}

/*Defining Functions*/

//Function To Generate Normal Noise Using The Box-Muller Transform Which Returns A Value In Between -6 to 6
double normal_rand() {
    double u1 = rand()/(double)RAND_MAX;
    double u2 = rand()/(double)RAND_MAX;
    double z = sqrt(-2.0*log(u1))*cos(2.0*M_PI*u2);
    return z;
}

double lorentzians(double t, double a, double M, double T) {
    double sum = 0.0;
    for (int m = 1; m <= M; m++) {
        sum += a * a / ((t - m * T) * (t - m * T) + a * a);               //Generating A Lorentzian
    }
    return sum;
}

double gaussians(double t, double a, double M, double T) {
    double sum = 0.0;
    for (int m = 1; m <= M; m++) {
        sum += exp(-1*pow(t-m*T, 2)/(2*a*a));                           //Generating A Gaussian
    }
    return sum;
}
//Noise Reduction By Using A Weighted Window Filter//

void weighted_window_filter(double *y, double *smoothedY_values, int n, float a,float T, char choice) {
    int i, j;
    float windowSize = a/2;
    
    if(choice == 'L'){				         //Filter For Lorentzian
	    for (i = 0; i < n; i++) {
		double weightedSum = 0.0;
		double weightSum = 0.0;
		
		int start = i - windowSize/2 ;		// Starting Index
		int end = i + windowSize/2 ;		// Ending Index
		
		if (start < 0) {
		    start = 0;
		}
		if (end >= n) {
		    end = n - 1;
		}
		double t=0;
		for (j = start; j <= end; j++) {
		    double t=fabs(i-j);
		    double weight = lorentzians(t,a,1,T);
		    weightedSum += y[j] * weight;
		    weightSum += weight;
		}
		smoothedY_values[i] = weightedSum / weightSum;	
	    }
    }
    else if(choice == 'G'){			         //Filter For Gaussian
	  for (i = 0; i < n; i++) {
		double weightedSum = 0.0;
		double weightSum = 0.0;
		
		int start = i - windowSize/2 ;		// Starting Index
		int end = i + windowSize/2 ;		// Ending Index
		
		if (start < 0) {
		    start = 0;
		}
		if (end >= n) {
		    end = n - 1;
		}
		double t=0;
		for (j = start; j <= end; j++) {
		    double t=fabs(i-j);                                           
		    double weight = gaussians(t,a,1,T);
		    weightedSum += y[j] * weight;
		    weightSum += weight;
		}
		smoothedY_values[i] = weightedSum / weightSum;	
	    }
	}
}	
