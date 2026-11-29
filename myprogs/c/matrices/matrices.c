#include <stdio.h>

/* program that illustrate a way to read and write to files, 
with dynamical allocation of 2D matrices, using pointers

Suppose the file namefile_input has the following form:

3                      // n
0.0  0.5  1.0          // matrix
1.5  2.0  2.5  
3.0  3.5  4.0 

*/

int main() {
  int n; 
  int j ,i ;
  double  **x;           // pointer to pointer to a double variable
  FILE *fpi , *fpo ;    // pointers to a particular type called FILE 


// opening the input file (only  to be read). See:  man fopen

  fpi=fopen("namefile_input","r") ;   

// reading from the file namefile_input 
  fscanf(fpi,"%d",&n) ;   // n=3 in the above example

//  printf("%d\n",n) ;         // just a check

  // setting the number of rows (depending on n) 

  x= (double **) calloc(n,sizeof(double *));  

// setting the number of columns (same n in this case) 
for(i=0; i<n; i++) x[i]= (double *) calloc(n,sizeof(double ));

// reading from namefile_input the matrix values 
 for(i=0; i<n; i++)      // row index
  for(j=0; j<n; j++)  fscanf(fpi,"%lf",&x[i][j]) ; //column index


// opening the output file (to be written). See:  man fopen
  fpo=fopen("namefile_output","w") ;

// writing to the file  namefile_output

  fprintf(fpo,"%d\n",n) ;

  for(i=0; i<=n-1; i++) 
  {
    for(j=0; j<=n-1; j++)  fprintf(fpo,"%3.1lf ",x[i][j]) ;
  fprintf(fpo,"\n") ; }


  free(x) ;

    return 0;

    }


