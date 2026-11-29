#include <stdio.h>

int main () {

  char text_1[100], text_2[100], text_3[100]  ;
  char *ta,*tb ;
  char message[] = "Hallo, I am a string" ;
  int i;

  printf("\n %s\n",message) ;

  i=0;

  /* while( (text_1[i]=message[i]) != '\0')*/

  while( message[i] != '\0') {
  text_1[i]=message[i];
  i++ ;}

  printf("\n Text_1: %s\n",text_1) ;


  ta=message;
   
    printf("\n Text_1: %s\n",ta) ;

  return 0;
}
