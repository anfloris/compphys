#include <stdio.h>
#include <math.h>
#include <stdlib.h>



int trid_solve(int,double* ,double*,double* ,double*,double*) ;

int  spline_int(int,double*,double*,double*,int) ;




// cubic_spline
int main() {

/* this program reads the n (also not regular) values x(j) y(j) value of a function and 
 the interpolates with a cubic spline on a set of regular npoints   
 input looks like this
 10                    n
0.0  0.5  1.0  1.5  2.0  2.5  3.0  3.5  4.0  4.5    x
1.0  0.93846981  0.76519769  0.51182767  0.22389078   -0.04838378    -0.26005195  -0.38012774  -0.39714981  -0.32054251   y
0.0 0.23106043      yp1, ypn


  1) read the function to be interpolated

  3) set the vectors dp d dm as vectors the tridiagonal system, where

  dp :  dp(1)=0.5 dp(j)=(x(j+1)-x(j))/6    j=2,n-1  
  d  :  d(1)=1  d(n)=1  d(j)= (x(j+1)-x(j-1)/3   j=2,n-1  
  dm :  dm(j)=(x(j+1)-x(j))/6   j=1,n-2 dm(n-1)=0.5    

  4) set the right-hand side vector of the tridagonal system b where

  b(1)= 3*(y(2)-y(1)/(x(2)-x(1))**2-yp1/(x(2)-x(1)))     
  b(j)=(y(j+1)-y(j))/(x(j+1)-x(j))-(y(j)-y(j-1))/(x(j)-x(j-1)) j=2,n-1
  b(n)= -3*(y(n)-y(n-1)/(x(n)-x(n-1))**2-ypn/(x(n)-x(n-1)))

  5) call the subroutine trid_solve that solve a tridiagonal system

  6) call a routine spline_int that has in input the vectors x(j),y(j), y2(j), 
  (x(j) also not regular) define the interpolating function given 
  by exprssion 3.3.3 pag 108 Numerical Recipes

  Comment: The coefficients
  for y"(1) y"(n) and the values b(1) b(n) are fixed given the values
  yp1=y'(1)  ypn=y'(n) through expression 3.3.5 pag. 108 Numerical Recipes) */
 


  int n, npoints=100; // npoints= number of points onto which interpolate 
  int j ;
  double  *b, *x, *d,*dm,*dp,*y,*y2 ;
  double  yp1,ypn ;

// read the number of values to be interpolated 
  scanf("%d",&n) ; 

  x=(double *) calloc(n,sizeof(double));
  y=(double *)calloc(n,sizeof(double));
  y2=(double *)calloc(n,sizeof(double));
  d=(double *)calloc(n,sizeof(double));
  dp=(double *)calloc(n-1,sizeof(double));
  dm=(double *)calloc(n-1,sizeof(double));
  b=(double *)calloc(n,sizeof(double));

// read the values to be interpolated
  for(j=0; j<=n-1; j++)  scanf("%lf",&x[j]) ;
  for(j=0; j<=n-1; j++)  scanf("%lf",&y[j]) ;

// read the values of the first derivatives at j=1 j=n
  scanf("%lf%lf",&yp1,&ypn) ;
  
// set the vectors dp d dm b defining the tridiagonal system
    dp[0]=0.5 ;
  d[0]=1  ;
  d[n-1]=1 ;
  dm[n-2]=0.5 ;
  b[0]= 3*( (y[1]-y[0])/pow((x[1]-x[0]),2) -yp1/(x[1]-x[0])   )  ;
  b[n-1]= -3*(   (y[n-1]-y[n-2])/pow((x[n-1]-x[n-2]),2) -ypn/(x[n-1]-x[n-2])   ) ;

  for(j=1;j<=n-2;j++) {
    dp[j]=(x[j+1]-x[j])/6.   ;
  d[j]= (x[j+1]-x[j-1])/3. ;
  dm[j-1]=(x[j]-x[j-1])/6.  ;  
  b[j]=(y[j+1]-y[j])/(x[j+1]-x[j])-(y[j]-y[j-1])/(x[j]-x[j-1])  ;
  }

// solve the tridiagonal system

  trid_solve(n,dp,d,dm,y2,b) ;



  free(d)   ;
  free(dp)  ;
  free(dm)  ;
  free(b)    ;




// interpolate onto a set of npoints
  spline_int(n,x,y,y2,npoints) ;

    return 0;
    }




int trid_solve(int n,double *dp,double *d,double *dm,double *x,double *r) {
     /*based on  D. Greenspan. Introduction to Numerical 
       Analisys and Applications pag. 47-53   
       solves for x a tridiagonal system of order n, 
       whose matrix is defined by the 3 vectors:
       dp= upper diagonal
       d=  diagonal
       dm= lower diagonal
       and
       r right hand side vector*/ 

// dummy variables
  int j ;
double  bet ;
double *gam ;



    gam=(double *) calloc(n-1,sizeof(double));

/* LU (simplified) decomposition for a tridiagonal matrix a
 Here x used temporarily as z. See: 
 D. Greenspan. Introduction to Numerical Analisys and Applications pag. 50-51  */

bet=d[0] ;

    if (bet==0.) { printf("Algorithm failed: bet=0 at first stage. See Num. Rec. pag. 43\n")  ;
		   return -1 ;}

x[0]=r[0]/bet  ;

for(j=1;j<= n-1;j++){
  gam[j-1]=dp[j-1]/bet   ;
  bet=d[j] -dm[j-1]*gam[j-1]  ; 
    if (bet==0.) { printf("Algorithm failed: bet=0. See Num. Rec. pag. 43\n")  ;
      return -1 ;}
    x[j]=(r[j]-dm[j-1]*x[j-1])/bet  ;
 }


for(j=n-2;j>= 0;j--) x[j]=x[j]-x[j+1]*gam[j] ; 



/* // test */
/* printf("dp\n") ; */
/* for(j=0; j<=n-2; j++)  printf("%lf\n",dp[j]) ; */
/*  printf("d\n");  */
/* for(j=0; j<=n-1; j++)  printf("%lf\n",d[j]) ; */
/*  printf("dm\n") ; */
/* for(j=0; j<=n-2; j++)  printf("%lf\n",dm[j]) ; */
/*  printf("gam\n") ; */
/* for(j=0; j<=n-2; j++)  printf("%lf\n",gam[j]) ; */
/*  printf("r\n");  */
/* for(j=0; j<=n-1; j++)  printf("%lf\n",r[j]) ; */
/*  printf("x\n");  */
/* for(j=0; j<=n-1; j++)  printf("%lf\n",x[j]) ; */




  

 printf("Solution of the trigonal system of order %i\n",n)  ;
    for(j=0; j<=n-1; j++)  printf("%lf\n",x[j]) ;


    return 0;
}


// declaration of functions neded by the function spline_int

int indloc(int,double *,double) ;

double func(double,double,double,double,double,double,double)  ;


int spline_int(int n,double* x,double* y,double* y2,int npoints) {
     /* cubic spline interpolation onto a set of npoints. Result printed in
 finterp.dat (wth te tabulated data), ready for xmgrace plot
 n = number of tabulated values
 x = tabulated abscissas (also not regular)
 y = tabulated function values
 y2= values of second derivatives in the tab. ascissas
 npoints = number of (regular) points onto which interpolate   */


// output variables
double *xtoi,*ytoi ;

// dummy variables
double  xinit,xend,step,xact,xj,xjpo,yj,yjpo,y2j,y2jpo ; 
int i,ind ;
FILE *fp  ;


xtoi=(double *) calloc(npoints,sizeof(double));
ytoi=(double *) calloc(npoints,sizeof(double));


 fp=fopen("finterp.dat","w") ;

// build the regular mesh onto which interpolate
xinit=x[0]  ;
xend=x[n-1] ;
step=(xend-xinit)/(npoints-1) ;


for(i=1;i<=npoints-1;i++) xtoi[i]=xinit+i*step  ;


for(i=0;i<=npoints-1;i++) {
  xact=xtoi[i]   ;
  ind=indloc(n,x,xact) ;
  xj=x[ind];
  xjpo=x[ind+1] ;
  yj=y[ind];
  yjpo=y[ind+1] ;
  y2j=y2[ind];
  y2jpo=y2[ind+1] ;
  ytoi[i]=func(xj,xjpo,yj,yjpo,y2j,y2jpo,xact) ;

  fprintf(fp,"%20.8lf%20.8lf\n",xtoi[i],ytoi[i]) ;
      }

fprintf(fp,"\n") ;

// write also the original given values
 for (i=0;i<=n-1;i++) fprintf(fp,"%20.8lf%20.8lf\n",x[i],y[i]) ;
 return 0;
}




int indloc(int n,double * x,double xact) {
 /*
 Given a non regular set of n increasing values stored in the vector x
 and a generic  xact, it returns the index j such as 
 x[j]<xact< x[j+1] */

// input variables
//   int n;
//double  xact;
//double, dimension(n)  x;
 
// dummy variables
     int nfrac,nl,nr ;

     if(xact<x[1])  return 1  ;
     else if (xact>=x[n-2]) return n-2 ;
  
     else {
       nl=0  ;
       nr=n-1 ;
       nfrac=(nl+nr)/2 ;

       while(!((xact>=x[nfrac])&&(xact<x[nfrac+1]))) {
	 if(xact>x[nfrac]) nl=nfrac  ;
	 else
	   nr=nfrac  ;
	 nfrac=(nl+nr)/2 ; 
	   }

     }

     return nfrac ;
  }

  double func(double  xj,double xjpo,double yj,double yjpo,double y2j,double y2jpo,double xact) 
{
 /* Calculates the cubic spline function in the interval 
 defined by the values xj xjpo 
 See Num. Rec. eq. 3.3.3. pag 108 */
 
// dummy variables 
    double   cdaux,a,b,c,d ;
   
cdaux=pow((xjpo-xj),2) ;
a=(xact-xjpo)/(xj-xjpo) ;
b=1.-a ;
 c=(1./6.)*(pow(a,3)-a)*cdaux ;
 d=(1./6.)*(pow(b,3)-b)*cdaux ;

 return a*yj+b*yjpo+c*y2j+d*y2jpo  ;

  }
