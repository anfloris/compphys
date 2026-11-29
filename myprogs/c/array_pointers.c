#include <stdio.h>

# define size 10


int main() {

  float x[size];
  float *fp;
  int i;

  for(i=0;i<size;i++){

    x[i]=0.5*(float)i;

    printf("\n i = %i x[%i]= %3.2f\n", i,i,x[i]);
    
      }

  fp=x;

    for(i=0;i<size;i++)

      printf("\n i = %i *(fp+%i) = %3.2f\n",i,i,*(fp+i));

    printf("\n");

  return 0;
}
