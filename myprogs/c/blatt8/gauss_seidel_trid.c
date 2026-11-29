#include <stdio.h>
#include <math.h>
#include <stdlib.h>



int trid_solve_gauss_seidel(int,double* ,double*,double* ,double*,double*,double*) ;



int main() {

/* this program solves a tridiagonal system with the Gaussian-Seidel method, assuming
that for the considered systems, this method converges.
See for example: A. M. Cohen, "Numerical Analysis", McGraw-Hill, pagg. 190-201.

  It reads the dimension n of the matrix, and coefficients of the three
vectors of the tridiagonal system.  
The input looks like this
 10                    ! n
0.0  0.5  1.0  1.5  2.0  2.5  3.0  3.5  4.0  4.5   
1.0  0.93846981  0.76519769  0.51182767  0.22389078   -0.04838378    -0.26005195  -0.38012774  -0.39714981  -0.32054251   dp (n-1) values 
0.0  0.5  1.0  1.5  2.0  2.5  3.0  3.5  4.0             !  dm (n-1) values 
0.0  0.5  1.0  1.5  2.0  2.5  3.0  3.5  4.0             !  b (n values)
*/
 


  int n; 
  int j ;
  double  *b,*d,*dm,*dp,*x,*x_ex ;

// read the number of values to be interpolated 
  scanf("%d",&n) ; 
  //  printf("%d\n",n) ; 
  x=(double *) calloc(n,sizeof(double)); 
  x_ex=(double *) calloc(n,sizeof(double)); 
  d=(double *)calloc(n,sizeof(double));
  dp=(double *)calloc(n-1,sizeof(double));
  dm=(double *)calloc(n-1,sizeof(double));
  b=(double *)calloc(n,sizeof(double));

// read the vectors of the tridiagonal sytem
  for(j=0; j<=n-1; j++)  scanf("%lf",&d[j]) ;
  for(j=0; j<=n-2; j++)  scanf("%lf",&dp[j]) ;
  for(j=0; j<=n-2; j++)  scanf("%lf",&dm[j]) ;
  for(j=0; j<=n-1; j++)  scanf("%lf",&b[j]) ;


  for(j=0; j<=n-1; j++) {
    if (d[j] ==0.) { 
      printf("One element of the diagonal is zero.\nNot possible to apply the Gauss-Seidel method.\n d(%d)=%lf\n",j,d[j]) ;
      return 0;}
  }



 
  for(j=0; j<=n-1; j++)  printf("%6.2lf ",d[j]) ;
  printf("\n");
  for(j=0; j<=n-2; j++)  printf("%6.2lf ",dp[j]) ;
  printf("\n");
  for(j=0; j<=n-2; j++)  printf("%6.2lf ",dm[j]) ;
 printf("\n");
  for(j=0; j<=n-1; j++)  printf("%6.2lf ",b[j]) ;
 printf("\n");

 for(j=0;j<= n-1;j++) x_ex[j]= 1-(pow(3,j)-1)/(pow(3,20)-1) ;

// solve the tridiagonal system



  trid_solve_gauss_seidel(n,dp,d,dm,x,b,x_ex) ;



  free(d)   ;
  free(dp)  ;
  free(dm)  ;
  free(b)    ;

  //for(j=0;j<= n-1;j++) x_ex[j]= 1-(pow(3,j)-1)/(pow(3,20)-1) ;

// for(j=0;j<= n-1;j++) printf("%20.8lf %20.8lf\n",x[j],x_ex[j]) ;
 printf("\n");
  return 0 ; }



int trid_solve_gauss_seidel(int n,double *dp,double *d,double *dm,double *x,double *b, double *x_ex)
{

// dummy variables
  int i=0,j , maxit=100 ;
  double x_mod=0,x_mod_old=0, prec=1.e-9 ;
// setting the starting values of the x vector
  for(j=0;j<= n-1;j++) x[j]= b[j]/d[j] ;

  for(j=0;j<= n-1;j++) x_mod= x_mod+x[j]*x[j] ;
  x_mod=sqrt(x_mod) ;
 
  for(j=0;j<= n-1;j++) printf("%d  %20.8lf %20.8lf\n",i,x[j],x_ex[j]) ;
  //  printf("abs(x_mod-x_mod_old)=%e\n",fabs(x_mod-x_mod_old) );


  while((fabs(x_mod-x_mod_old)/x_mod_old> prec)) { i=i+1 ;
  if (i==maxit-1) break ; 

  x[0]=(b[0]-dp[0]*x[1])/d[0] ;
  
  for(j=1;j<= n-2;j++) x[j]=(b[j]-dm[j-1]*x[j-1]-dp[j]*x[j+1])/d[j];

  x[n-1]=(b[n-1]-dm[n-2]*x[n-2])/d[n-1] ;

  x_mod_old=x_mod;
  for(j=0;j<= n-1;j++) x_mod= x_mod+x[j]*x[j] ;
  x_mod=sqrt(x_mod) ;

   for(j=0;j<= n-1;j++) printf("%d  %20.8lf %20.8lf\n",i,x[j],x_ex[j]) ;
  printf("abs(x_mod-x_mod_old)/x_mod_old=%e\n",fabs(x_mod-x_mod_old)/x_mod_old );

  }

  if (i==maxit){
      printf("The alghoritm does not converge.\nNot possible to apply the Gauss-Seidel method.\n ") ;
 printf("abs(x_mod-x_mod_old)/x_mod_old=%e\n",fabs(x_mod-x_mod_old)/x_mod_old );
 printf("requested precision=%e\n",prec ); }
  else
    {
   for(j=0;j<= n-1;j++) printf("%d  %20.8lf %20.8lf\n",i,x[j],x_ex[j]) ;
 printf("abs(x_mod-x_mod_old)/x_mod_old=%e\n",fabs(x_mod-x_mod_old)/x_mod_old );
  printf("requested precision=%e\n",prec ); 
}               
 
  return 0 ;
}
