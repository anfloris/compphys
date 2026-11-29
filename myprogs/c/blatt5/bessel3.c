#include <stdio.h>
#include <stdlib.h>
//#include <math.h>      // for sqrt




double bes_dec(int ndec,double b,double c, double x){
  return (2.*ndec/x)*b-c;
}

int  main (int argc , char *argv[]) {


/* 1) take in input a value of n and x */
/* 2) compute the Bessel function J(n,x), using 
the downward  recursive relation
 J(i-1,x)=(2.*i/x)*J(i,x) -J(i+1,x) (Miller algorithm)
See  Num. Rec. pag.228  */


  int ndec, n, i, acc=10 ;  
  double a,b=1.,c=0., r, max=1.e+10 , x, bessel=0.; 

   n=atoi(argv[1]) ;
   x=atof(argv[2]) ;

   if (x==0.) 
     { if (n!=0) {

	 bessel=0. ;
       printf("J(%d,%6.3lf)= %15.10lf\n",n,x, bessel);
       return 0 ;}
	 else x=1./max ;
       }

   ndec=99;
//   printf("N = %d \n",ndec);

//   a= J(i-1)  b=J(i)  c= J(i+1)

   for(i=ndec; i>=1; i--){

//     if (fabs(b)>=max){ c=c/max  ; b=b/max ;r=r/max ;
//         bessel=bessel/max ;}      

     if (i==n) bessel=b   ; //save the not-normalized value at desired n
     r=r-(double)(i%2-1)*b  ;
//     printf("%d %40.3f %40.3f \n", i, b,r); 
     a = bes_dec(i,b,c,x) ;    // compute J(i-1)
     c=b;
     b=a;
   }


   r=2.*r ;

   r=r+a ;
   if (n==0) bessel=a ;

   bessel=bessel/r;      // renormalize

//   printf("J(%d,%6.3lf)= %15.10lf %8.5lf    \n",n,x, bessel,r);
   printf("J(%d,%6.3lf)= %15.10lf\n",n,x, bessel);
     return 0;

}
