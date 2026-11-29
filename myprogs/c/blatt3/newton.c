#include <stdio.h>
#include <stdlib.h>
#include <math.h>

double funzione (double x);

double derivata (double x) ;


main () {  
  
  double func,deriv, prec=1.e-10, x1,x2 ;
  int  i=0 ;
  
  printf ("Starting value x_0=\n")  ;  

  scanf("%lf",&x1) ; 

  func=funzione(x1) ;

  deriv=derivata(x1); 
  
  x2=x1-func/deriv  ;
    
  while (fabs(x2-x1)> prec)  {
      
    i=i+1 ;
    
    x1=x2 ;
    
    func=funzione(x1) ;
    
    deriv=derivata(x1) ;

    x2=x1-func/deriv ;

    printf("  x(%i)=  %20.13lf    |x1-x2|=%8.1e\n",i,x2,fabs(x1-x2) ) ;
      
    }
  
  printf("\t The root is x= %16.12lf    |x1-x2|=%8.1e  f(%16.12lf)= %8.1e \n", x2, fabs(x2-x1),x2, func) ;
  
}


double funzione (double x) 
     
{
  
  double value ;
  
  value = pow(x,3)+2*pow(x,2)+10*x-20 ;

  return  value ;

}


double derivata (double x) {
  
  
  double value ;
  
  value=  3*pow(x,2)+4*x+10 ;
  
  return value ;
}

