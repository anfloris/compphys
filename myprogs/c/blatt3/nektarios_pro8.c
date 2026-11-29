#include <stdio.h>
#include <stdlib.h>

double bes_one(int n){
   if ( n>1 ) 
      return 2.*(n-1)*bes_one(n-1)-bes_one(n-2);
   else
      if (n==0) return (double)0.76519768655796655145;
      if (n==1) return (double)0.44005058574493351596;
      if (n<0) {printf("Invalid Bessel function index");return -1;}
}

int main(){
   int n;
   double bes;
   for(n=0; n<8; n++){
      bes =  bes_one(n); 
      printf("%d %20.10f \n", n, bes);
   }
}
