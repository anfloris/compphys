#include <stdio.h>
#include <stdlib.h>


double factorialx (double x1 , int n1);

main (int argc, char** argv) {


  float sign;
  int n , i ;
  double sum=0. ,x  ;


  x=atof(argv[1]) ;

  n=atoi(argv[2]) ;

  printf("%f %i\n", x,n) ;

    sign=+1. ;

    for(i=1; i<=n; i=i+2) {
      
      sum=sum+sign*factorialx(x,i);
      sign=-sign ;

    } ;

    printf("sin of %f is %f\n", x,sum) ; 

}


double factorialx (double x1 , int n1) {

  float value;

  if (n1!=0) value= factorialx(x1,n1-1)*x1 /((double) n1) ; 
  else value=1.;

    return value;
} 
