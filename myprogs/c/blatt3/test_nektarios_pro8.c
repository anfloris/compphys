#include <stdio.h>
#include <stdlib.h>

//double bes_one(int n, double x){
float bes_one(int n, double x){

 
  if ( n>1 ) 
      return 2.*(n-1)*bes_one(n-1,x)-bes_one(n-2,x);
   //   else
  //      if (n==0) return (double)0.76519768655796655145*x;
  //    if (n==1) return (double)0.44005058574493351596*x;
         if (n==0) return (double)0.765198*x;
         if (n==1) return (double)0.440051*x;
      if (n<0) {printf("Invalid Bessel function index");return -1;}
}



int main(){
   int n;
   double bes ,x;
   //   printf("n?\n");
   //   scanf("%d",&n);

   printf("x?\n");

   scanf("%lf",&x);
 
   for(n=0; n<8; n++){
      bes =  bes_one(n,x); 
      printf("%d %20.10f \n", n, bes);
   }
}
