#include <stdio.h>


int main(){

  long x1=0,x2=1,x3,i ;
  const int num=20;



  for(i=1; i<=num; i=i+1){

    x3=x2+x1 ;
    
    printf("\n %i", x3);
    x1=x2;
    x2=x3;
}

  printf("\n");

  return 0 ;
}
