/*Aram Gorgis
 * 2. Uebung
 * Aufgabe 6
 * Intervallhalbierungsmethode
 *
 * remember to use the option -lm when compiling with gcc
 * do not enter negertiv values
 */
#include <stdio.h>
#include <math.h>

float funktion(float x);

int main()
{

float xl=0,xr=2,xm;    /*xl=xlinks, xr=xrechts, xm=xmitte*/
int i;             /*i=counter*/


/*printf("---Intervallhalbierungsmethode---\n");
printf("Pleas insert two values to aproximate the zero\n");
printf("First insert a value left of the zero: ");
scanf("%lf",&xl);
printf("Now instert a value right of the zero: ");
scanf("%lf",&xr);
printf("\n");*/

for (;;)
  {i++;
xm = 0.5*(xl+xr);

if (funktion(xm)<0) 
	xr =xm;
else if (funktion(xm)>0)
	xl=xm;
else if (fabs(xl-xr)==0)

	break;
printf("func = %40.35f\n",funktion(xm));
printf("xl  = %40.35f\n",xl);
printf("xr  = %40.35f\n",xr);
printf("fabs(xm-xr) = %40.35f\n",fabs(xm-xr));
printf("The zero is at %40.35f\n",xm);
printf("Number of iterations= %d\n",i);
}
}
float funktion(float x)
{
	float f;
	f = cos(x)-log(x);
	return f;
}



/* comments 
1) The precision of 6 digits was on the root, not on the function. 
2)Dont use the condition == with float numbers.  Use somethng like while (fabs(xm-xl) > prec) ; where prec=1.e-06 
3)  The code does the job for the particular function cos(xm)-log(xm) in which f(a)>0 f(b)<0  (a,b initial left and right values). But the algorithm is not general enough. Already for the  function -[cos(xm)-log(xm)], it would fail. 
-----------------------------
POINTS 5/6


*/
