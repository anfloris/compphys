#include <stdio.h>
#include <stdlib.h>

double factorial(double n){

  if (n!=0) n=n*factorial(n-1);  else  n=1;
    return n;
}


int main (int argc, char* argv[]) {

  double n, fact;

  n=atof(argv[1]);

  fact=factorial(n) ;

  printf("\n%.0f!= %.0f \n",n,fact) ;

  return 0;
}

