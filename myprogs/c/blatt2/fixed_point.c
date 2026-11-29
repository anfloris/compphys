#include <stdio.h>



main() {

  int  i=0;
  double a, x=1, x2=2, prec=1.e-6 ;

 
  printf("\n Insert the value of a:\n");

  scanf("%lf", &a)  ;

  printf("\n a= %f\n",a);

 
  while(fabs(x2-x)> prec ){
    i++ ;
    x2=x ;
    x=0.5*(x+a/x) ;

     printf("\n x(%d)= %.15f\n",i,x);

  }


  printf("\nsquare root of a=  %f is  %f\n",a,x);


}
