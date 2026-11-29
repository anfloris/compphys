#include <stdio.h>

/* program that illustrate a simple way to read and write to files.
Suppose the file namefile_input has the following form:

10
0.0  0.5  1.0  1.5  2.0  2.5  3.0  3.5  4.0  4.5

*/

int main() {
  int n; 
  int j ;
  double  *x;           // pointer to a double variable 
  FILE *fpi , *fpo ;    // pointers to a particular type called FILE 


// opening the input file (only  to be read). See:  man fopen

  fpi=fopen("namefile_input","r") ;   

// reading from the file namefile_input 
  fscanf(fpi,"%d",&n) ;   // n=10 in the above example

  // allocating (and setting to zero) 
  // the pointer depending on the value n read 
  x= (double *) calloc(n,sizeof(double));

// reading from namefile_input the array of values 
// sparated by spaces
//  (from the second line)
 
  for(j=0; j<=n-1; j++)  fscanf(fpi,"%lf",&x[j]) ;


// opening the output file (to be written). See:  man fopen
  fpo=fopen("namefile_output","w") ;

// writing to the file  namefile_output

  fprintf(fpo,"%d\n",n) ;

  for(j=0; j<=n-1; j++)  fprintf(fpo,"%3.1lf\t" ,x[j]) ;


  free(x) ;

    return 0;
    }


