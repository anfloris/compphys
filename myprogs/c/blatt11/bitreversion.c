#include <stdio.h>
#include <stdlib.h>


int main() { 

/*This routine executes the bit reversal operation, that is an
important step of the FFT algorithm. See Numerical Recipes pagg.
490-502. In particular for bit reversal see pag. 499-500.
*/
  int i,j,N,k ;
  double *data, temp ; 

// read the number of input values 
  scanf("%d",&N)  ;
  printf("Number of input values:\n");
  printf("%d\n",N);
  data=(double *)  calloc(N,sizeof(double)) ;

  for(i=0;i<N;i++) scanf("%lf",&data[i])  ;
  printf("Input array with original order:\n") ;
  for(i=0;i<N;i++) printf("%f ",data[i])  ;
  printf("\n") ;
  j=0;
  for (i=0;i<N-1;i++) {
    if (i < j) {
   temp=data[i];
   data[i]= data[j] ;
   data[j]= temp  ;
    }
    k=N >> 1;   // basically k=N/2           
    /* >> operator that right-shift the bit-sequence of N, replacing
       with zeros the empty bit left on the left.
       Suppose N=20, its binary representation will be
       10100. Then N>>1 returns 01010, i.e. 10.
       N>>2 returns 00101, i.e. 5.

       << operator that left-shift the bit-sequence of N, replacing
       with zeros the empty bit left on the right.
       Suppose N=20, its binary representation will be
       10100. Then N<<1 returns 101000, i.e. 40.
       N<<2 returns 1010000, i.e. 80.
    */

    while (k <= j) {
      j -= k;
      k >>= 1;             // basically k=k >> 1 i.e. k=k/2 
    }
    j += k;
  }

 printf("Input array with bit-reversed order:\n") ;
for(i=0;i<N;i++) printf("%f ",data[i])  ;
 printf("\n") ;

}
