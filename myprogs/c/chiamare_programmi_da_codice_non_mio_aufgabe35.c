/************************************************************/
/* PROGRAM:     aufabe35.c                                  */
/*                                                          */
/* AUTHORS:     Bojana Petrovic, Rene Dallinger             */
/* DATE:        January, 2008                               */
/* SYNOPSIS:    Testing random number generator drand48()   */
/* COMMENT:     Compile with                                */
/*              cc -Wall -lc -o aufgabe35 aufgabe35.c       */
/************************************************************/

#include <stdio.h>
#include <stdlib.h>

#define SEED 68111            /* seed for drand48() */
#define SEQLEN 1000           /* lenght of the sequence of pairs
                                 of random numbers to be generated */

int main()
{       
  int i;
  double x,y;
  double drand48(void);
  void srand48(long seed);
  char name1[]="tmp_data.dat";       /* data file for plotting */
  char name2[]="tmp_control.plt";    /* control file for gnuplot */

  FILE *file1, *file2;               /* declare FILE pointers */

  file1 = fopen(name1, "w");         /* open the data file for writing */
  file2 = fopen(name2, "w");         /* open the control file for writing */

  printf("\nTesting random number generator drand48()\n\n");
  printf("Generating 2x%d random numbers ...\n\n",SEQLEN);

  srand48(SEED);                     /* initialize drand48 */

  for (i=1;i<=SEQLEN;i++)            /* loop from 1 to SEQLEN */
  {
    x=drand48();                     /* generate a pair */
    y=drand48();                     /* of random numbers */
    fprintf(file1,"%fl %fl\n",x,y);  /* write a pair of random numbers into a file */
  }

  fclose(file1);                     /* close the data file */

  printf("Preparing graphical presentation ...\n\n");

  /* generate the control file for gnuplot */

  fprintf(file2,"set xlabel 'odd terms of random number sequence'\n");  
  fprintf(file2,"set ylabel 'even terms of random number sequence'\n");  
  fprintf(file2,"set nokey\n");  
  fprintf(file2,"plot 'tmp_data.dat' u 1:2\n");  
  fprintf(file2,"pause -1  'Hit return to continue and delete temporary files'\n");  

  fclose(file2);                     /* close the control file */

  system("gnuplot tmp_control.plt"); /* make plot using gnuplot */

  system("rm tmp_data.dat tmp_control.plt");  /* remove temporary files */
                                              /* comment this line out to view
                                                 the contents of temporary files */

  printf("\n");

  return(0);
}               

