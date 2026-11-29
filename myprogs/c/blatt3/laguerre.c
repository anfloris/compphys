#include <stdio.h>
#include <stdlib.h>

double lag(int n, double x)
{
  if ( n>1 ) 
    
    return (double)  (1./n) * ( (2*(n-1)+1-x) * lag(n-1,x) -(n-1)* lag(n-2,x) );
  
  if (n==0) return (double)1.;
  if (n==1) return (double) 1-x ;
  if (n<0) printf("Invalid Laguerre function index");return -1;
}



int main(){
  int n, nx, j;
  double lag_act ;
  double *x ;
  FILE *fpi, *fpo ;
  
  fpi=fopen("x_values","r") ;
  fpo=fopen("laguerre_out","w") ;
  
  fscanf(fpi,"%d",&nx) ;
  
  // test
  //printf("%i\n",nx) ;

  x = (double *) calloc (nx,sizeof(double))  ; 

  for (j=0; j<=nx-1; j++) fscanf(fpi,"%lf",&x[j]) ; 
 
  fprintf(fpo,"n/x") ;
  for (j=0; j<=nx-1; j++) fprintf(fpo,"\t %13.1lf \t",x[j]) ;

  fprintf(fpo,"\n") ;

  for(n=0; n<=12; n++){

    fprintf(fpo,"%i", n);
    
    for (j=0; j<=nx-1; j++) {
      
      
      lag_act =  lag(n,x[j]);
      fprintf(fpo,"\t %13.10lf \t ", lag_act);
   }
    fprintf(fpo,"\n");
    
  }
  
  
}
