#include <stdio.h>
#include <math.h>


float cosmlog (double x) {

  float value;

  value=  cos(x)-log(x);

  return value ;
} 


int main () {

  float   func, func_xl, func_xr;
  double prec=1.e-10, x, xl, xr, temp;

  int i=0;

  printf("Left value:") ;
  scanf("%lf",&xl);
  printf("Right value:") ;
  scanf("%lf",&xr);

  func_xl=cosmlog(xl);
  func_xr=cosmlog(xr) ;
 

  if (func_xl*func_xr > 0.) {
    printf("\n Wrong guessed interval f(xl)*f(xr)=%f > 0\n",func_xl*func_xr);
    return 0;}
  
  if (func_xl<0) {temp=xl; xl=xr; xr=temp;}   
 
 while (fabs(xr-xl)>prec){
   i++;
   x=(xl+xr)*0.5 ;
   func=cosmlog(x);
   if (func > 0.) xl=x ; else xr=x;
   printf("x(%d)= %.7f  |xr-xl|= %.1e\n",i,x,fabs(xr-xl));
 }

  printf("\n The root is x = %.6f, |xr-xl|= %.1e, f(%.6f)=%.1e\n",x,fabs(xr-xl),x,func);

			     
  return 0;
}



