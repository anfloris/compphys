#include <stdio.h>
#include <math.h>
#include <stdlib.h>



int main () {


    double x,y ;
    int  i,seed,ntotran ;
    FILE *fpo ;

    fpo=fopen("random_points","w") ;


    printf("number of random points to be generated:\n") ;
    scanf("%d",&ntotran) ;

    //    ntotran= pow(10,4) ;
    
    seed=68111  ;
    srand48(seed) ;

    
    for(i=1; i<=ntotran; i++) {
       
       x=drand48() ;
       y=drand48() ;
       
      fprintf (fpo, "%10.5f   %10.5f \n", x,y) ;
    }


return 0;

 }
