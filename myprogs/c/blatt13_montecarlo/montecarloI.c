#include <stdio.h>
#include <math.h>
#include <stdlib.h>

int main () {


    double x,sum ;
    int  i,j,nstep,nsample,box ;
    long int seed;
    FILE *fpo ;
    double *prob ;

    fpo=fopen("probability_montecarlo.dat","w") ;

    //    printf("number of steps:\n") ;
    //scanf("%d",&nstep) ;

    printf("number of samples:\n") ;
    scanf("%d",&nsample) ;
    printf("nsample= %d\n",nsample) ;
    
       nstep= pow(10,2) ;



       prob=(double *) calloc (2*nstep+1,sizeof(double)) ;


       for(j=1; j<=nsample; j++) {

	 //	 seed=68*j*3-23  ;
	 	         seed=68*j-456  ;
		 //	 seed=(unsigned) time(NULL)   ;
		 //	 printf("%d %d \n ",j, seed) ;
	 srand48(seed) ;

	 box=100 ;
    
    for(i=1; i<=nstep; i++) {
       
       x=drand48() ;
       //       y=drand48() ;
       
       if (x < 0.5)  
       box=box-1 ; 
       else
       box=box+1 ;
       
       //       fprintf (fpo, "%d  %d \n", box,i) ;
    }

    prob[box]=prob[box]+1.  ;

       }

       sum=0.   ;
	
	 for(i=0; i<=2*nstep; i++) {

	   prob[i] = prob[i]/nsample ;
	   sum=sum+prob[i] ;
	   fprintf(fpo, "%d %7.5f %7.5f \n", i-100, prob[i],
		   exp(-nstep*log(2.) + lgamma(nstep+1.) - 
		lgamma((2.*nstep-i)/2.+1.) - lgamma(i/2.+1.))) ;

	 }

	 //       printf(" sum of probabilities= %14.9f \n", sum) ;

       free(prob) ;
       fclose(fpo) ;

return 0;

 }
