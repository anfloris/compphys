program bisection


  implicit none

  real :: func, func_xl, func_xr
  real(kind=8) :: prec=1.e-9, x,  xl, xr,temp
  real :: funzione 
  external funzione
  integer :: i=0, sign=1
  
  print*,'Left value='
  read*, xl
  print*,'Right value='
  read*, xr

  func_xl=funzione(xl)
  func_xr=funzione(xr) 


  if (func_xl*func_xr > 0.) then

    write(*,900) func_xl*func_xr
    stop
 endif
 

 if (func_xl<0) then 
    temp=xl; xl=xr; xr=temp
 endif

  do while (abs(xr-xl)> prec)
     i=i+1

     x=(xl+xr)*0.5

     func=funzione(x)

    if (func > 0.) then 
         xl=x 
      else 
         xr=x
         endif

      write(*,'(2x,"x(",i2,")=",2x,f20.13,4x,"|xr-xl|=",&
           & e8.1)') i,x,abs(xr-xl)

   enddo

   write(*,9010) x, abs(xr-xl),x, func

900 format ("Wrong guessed interval f(",f10.5,")*f(",f10.5,")=",&
         & f10.5">0")
9010 format (4x,'The root is x=',f16.12,4x,'|xr-xl|=',e8.1,2x,&
          &'f(',f10.6,') =',e8.1)


 
end program bisection

real function funzione (x) 

  real(kind=8) :: x

!  funzione=  cos(x)-log(x)
  funzione=  x**3 +2*x**2 +10*x -20
end function funzione




