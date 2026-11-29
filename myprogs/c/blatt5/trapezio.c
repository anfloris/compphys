#include <stdio.h>
#include <stdlib.h>
#include <math.h>      

#define pi 3.14159265358979

//program trapezio

double f(double) ;

int  int_trap(double,double,double) ;


int main() {

int  i ;
double a,b,x, prec=1.e-10 ;

 printf("left[PI UNITS]=\n") ;
 scanf("%lf", &a) ;

 printf("right[PI UNITS]=\n") ;
 scanf("%lf", &b) ;

 a=a*pi ; 
 b=b*pi  ;

 int_trap(a,b,prec) ;

	   return 0;
	   }


double f(double x) {
  return sin(x) ; 
    }


int int_trap(double a,double b,double prec){

/*  CALCULATES THE INTEGRAL OF A FUNCTION FUNC */
/*  IN THE INTERVAL [a,b] ITERATING UNTIL THE */
/*  PRECISION PREC IS REACHED */
/*  FORMULA= */
/*  INTEGRAL(N)=0.5*INTEGRAL(N-1)+(1/2**(N-1))*(B-A)*SUM */

/*  SUM ADDS ADDITIONAL 2**(N-2) POINTS RELATIVE TO THE N-1 */
/*  ITERATION  */
  
  int  n=1,i,ipoints=2, ninter ;
  double  baux,inint ;
  double  intnew,intold,sum  ;

  inint=b-a ;
  intnew=0.5*inint*(f(a)+f(b)) ;
  printf("  %3d %20.10lf\n",n,intnew);
  baux=inint;
  
  while ((fabs(intnew-intold)> prec)||(n<5)) {

    intold=intnew ;
     n=n+1 ;
     ninter=pow(2,(n-1)) ;
     baux=baux/2. ; 
     sum=0.  ;
       for(i=1;i<=ninter;i=i+2) {   // only the odd i =  adding 2^(n-2) extra points
	 ipoints=ipoints+1 ;
	 sum=sum+f(a+i*baux) ;
       }
  
       intnew=0.5*intold+(1./((double)ninter))*inint*sum ;
     
  printf("  %3d %20.10lf%20.10lf %10d\n",n, intnew, fabs(intnew-intold),ipoints) ;
						
						}

  return 0;

  }


