#include <stdio.h>
int main() {

  int i,j,limit;


  printf ("\n prime numbers under which number?\n");

  scanf("%i",&limit) ;

  for (i= 1; i<= limit; i=i+1) { 

    for(j= 1;j<=i;j=j+1) {

      if (i%j == 0 && j!=1 && j!=i) break;

      if (j== i-1 || i==1) printf("\n %i",i) ; 

			  }

			  }


  printf("\n");

  return 0;
}
