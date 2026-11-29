/*********************************************************/
/* PROGRAM:    r(andom) w(alker)_1d.c                    */
/*                                                       */
/* AUTHOR      Adriaan Schakel                           */
/* DATE:       March, 2006                               */
/* SYNOPSIS:   Generates a 1D rondom walk of max NSTEPS  */
/*             steps and determines the end-to-end       */
/*             distance                                  */
/* REFERENCE:  Binder & Heermann, Sec. 3.2               */
/* APPROACH:   Uses stdio.h and stdlib.h library         */
/* COMMENTS:   The program is a bit silly in that for    */
/*             each length n of the walk new             */
/*             configurations are generated.  It is      */
/*             better to generate only walks of length   */
/*             NSTEPS and extract the informaiton for    */
/*             shorter ones by saving intermediate       */
/*             results.                                  */
/*********************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 2.*asin(1)
#define NSAMPLES 100000     /* number of random walks      */
#define NSTEPS 100          /* max length of random walk   */

double ran(void);

int
main(void)
{
  int x[NSAMPLES],       /* coordinate of walk  */
    i,                   /* sample loop counter  */ 
    j,                   /* walk loop counter  */
    histo[2*NSTEPS+1],   /* histogram */
    ir;                  /* random integer denoting the next direction */

      
  FILE *output;                           /* save data in rw_1D.dat */
  output = fopen("rw_1D.dat","w");

  for (j=0; j<=2*NSTEPS; j++) 
    histo[j]=0;

  printf("NSTEPS = %d \n",NSTEPS);     

  srand48(68111);

  for (i=0; i<NSAMPLES; i++) {
    x[i]=0;
    for (j=1; j<=NSTEPS; j++) {       /* generate one step */
      ir = ran()*2;
      switch(ir) {
      case 0:
	x[i] += 1;
	break;
      case 1:
	x[i] -= 1;
	break;
      default:
	printf("\nerror: unknown direction %d\n", ir);
	break;
      }
    }
    histo[NSTEPS+x[i]]++;
/*     printf("%d %ld \n",i,x[i]);      */
  }



  for (j=0; j<=2*NSTEPS;) {  

 /* compare with exact result  */

    fprintf(output,"%d %f %f\n",j-NSTEPS,(double) histo[j]/NSAMPLES, 
	    exp(-NSTEPS*log(2.) + lgamma(NSTEPS+1.) - 
		lgamma((2.*NSTEPS-j)/2.+1.) - lgamma(j/2.+1.)));
 
    j+=2;
  }
  fclose(output);

  return (0);
}


/*********************************************************/
/* FUNCTION:   ran                                       */
/* AUTHOR      Adriaan Schakel                           */
/* DATE:       August, 2001                              */
/* FUNCTION:   Generates random number [0,1)             */
/* RETURN:     random number                             */
/* USAGE:      [main] ran() -> .32929292                 */
/*********************************************************/

double
ran(void)
{
  /* drand48() generates an integer between [0,1) */

  
  return (drand48());
}






