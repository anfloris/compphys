#include <stdio.h>


int main () {

  float x;
  float *fp, *fp2 ;
  char  *fpc;

  x=6.5 ;
  printf("\n Value of x is = %3.2f. Address of x is %i\n",x,&x) ;

   fp= &x ;

   printf("\n Address of x is %i, value is %3.2f\n",fp,*fp) ;


   *fp= 9.2 ;

   printf("\n New value of x is %3.2f = %3.2f = *fp \n", x,*fp);

   *fp=*fp+1.5 ; 

   printf("\n Final value of x is %3.2f\n",x)  ;

   fpc=(char*)fp;

   printf("\n Address fpc is %i\n",fpc);

   printf("\n Value in address fpc is %3.2f\n",*fpc);

  
   fp=fp+1;

   fpc=fpc+1;

   printf("\n Address fp+1 is %i, address fpc+1 is %i  (different!)\n",fp,fpc) ;

   printf("\n Value in address fp+1 is %3.2f, in address fpc+1 is %3.2f (both not yet assigned!)\n",*fp,*fpc) ;

   printf("\n") ;
  return 0;
}
