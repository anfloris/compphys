#include <stdio.h>
#include <math.h>
#include <stdlib.h>


int main(int argc, char** argv) {



  double root ;
  double a;   // use  scanf("%f",&a) if a is float

  switch (argc) {


  case 1 : printf("\n insert value a=\n") ; scanf("%lf",&a);   break; 

  case 2 : a=atof(argv[1]) ; break;
    
  default : printf("\n Usage: sqrt.x n OR sqrt.x \n") ; return -1 ; 
}
  printf("\n a= %f\n",a);
  root=sqrt(a);
  printf("\n sqrt of a =  %f \n",root) ;

  return 0;
}
