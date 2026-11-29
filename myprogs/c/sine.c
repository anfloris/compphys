#include <stdio.h>
#include <math.h>


int main(){

  int angle_degree=0;
  float angle_radian, value, pi;

 
  pi=M_PI;

  while (angle_degree <= 360) {


    angle_radian=angle_degree*pi/180. ;
    value= sin(angle_radian);
    printf("\nSin of an angle of %i degrees is %f  \n",angle_degree,value) ;

    angle_degree   =angle_degree+ 10 ;

}





  return 0;
}
