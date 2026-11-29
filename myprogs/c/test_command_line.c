#include <stdio.h>
#include <stdlib.h>

int main (int argc, char* argv[]) {

  int i;
  char car;

  /*  1) char* argv[] is an array of pointers to the first characters of
         the strings given in input

      2) due to the fact that the name of an array is a pointer to its
         first element, (i.e. given an array of integers int bibbo[10], 
         bibbo is the pointer to bibbo[0] => *bibbo=bibbo[0]) , 
	 argv is a pointer to
         argv[0], that in turn is a pointer to a character. 
         so, argv is a pointer to a pointer to a character. That's way
         instead of char* argv[], you can write  char** argv */
 


  // Printing the string whose pointer to its first character is argv[0]
  // *argv=argv[0]
  printf("\n\nPrinting the string whose pointer to its first character is argv[0]:\n\n");
  printf("%s\n\n",argv[0]);   // or  printf("%s\n",*argv);
 

  // Printing all the strings
  printf("Printing all the strings:\n\n");
  for (i=0;i<argc;i++) printf("%s %s",argv[i],(i<argc-1)?" ":"\n\n");
  //  the same, note that *(argv+i)=argv[i]
  //for (i=0;i<argc;i++) printf("%s %s",*(argv+i),(i<argc-1)?" ":"\n");

 

  //  Printing (as a characters )the first characters of each string.
  //  Note that *(argv+i)=argv[i] *argv[i]=first_characterof_string_i
  //  so:: **(argv+i)=first_characterof_string_i
  printf("Printing (as a characters) the first characters of each string:\n\n");
  for (i=0;i<argc;i++) printf("%c %s",**(argv+i),(i<argc-1)?" ":"\n\n");



  // Printing (as a characters) all the characters of the first string. Each 
  // string has an additional element '\O' at the end.
  printf("Printing (as a characters) all the characters of the first string:\n\n");
  i=0; while ((car=*(*argv+i)) !='\0') {i++; printf("%c %c",car,' ');}
  printf("\n\n") ;



  //  Printing (as a characters)the SECOND characters of each string.
  //  Note that argv[i]+j is the pointer to the j 
  //  character of the string i, or *(argv+i)+j. The corresponding 
  //  characters will be  *(argv[i]+j)  or  *(*(argv+i)+j).  
  printf("Printing (as a characters) the SECOND characters of each string:\n\n");
  for (i=0;i<argc;i++) printf("%c %s",*(argv[i]+1),(i<argc-1)?" ":"\n");
  //  the same with the pointer to pointer notation
  //for (i=0;i<argc;i++) printf("%c %s",*(*(argv+i)+1),(i<argc-1)?" ":"\n");



  //  Printing (as a characters)the THIRD characters of each string.
  //  Note that argv[i]+j is the pointer to the j 
  //  character of the string i, or *(argv+i)+j. The corresponding 
  //  characters will be  *(argv[i]+j)  or  *(*(argv+i)+j).  

  printf("Printing (as a characters) the THIRD characters of each string:\n\n");

  //  for (i=0; i< argc;i++) printf ("%c\n\n",*(argv[i]+2)) ;

  for (i=0; i< argc;i++) printf ("%c\n\n",*(*  argv+i)) ;



  return 0;
}

