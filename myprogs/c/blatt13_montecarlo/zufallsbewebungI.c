#include <stdio.h>
#include <math.h>
#include <stdlib.h>

int main () {


    double x,y ;
    int  i,seed,nstep,box ;
    FILE *fpo ;

    fpo=fopen("random_walk","w") ;

    printf("number of steps:\n") ;
    scanf("%d",&nstep) ;

    //    nstep= pow(10,4) ;
    
    //    seed=68111  ;
    seed=68  ;
    srand48(seed) ;
    box=0 ;
    
    for(i=1; i<=nstep; i++) {
       
       x=drand48() ;
       //       y=drand48() ;
       
       if (x < 0.5)  
       box=box-1 ; 
       else
       box=box+1 ;
       
       fprintf (fpo, "%d  %d \n", box,i) ;
    }


return 0;

 }
