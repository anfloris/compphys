#include <stdio.h>


main (int argc, char** argv) {

  /* argv pointer to a pointer to a character,
, thet is a pointr to a character array, tht is an 
array of character strings
 */
  int a,b,c ;


  a=atoi(argv[1]); 

  b=atoi(argv[2]); 
  
  c= a+b ;

  printf("\nsum= %i",c) ;
  printf("\n");
}
