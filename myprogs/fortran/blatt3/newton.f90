program newton


  implicit none

  real :: func,deriv
  real(kind=8) :: prec=1.e-10, x1,x2
  real :: funzione 
  external funzione
  real :: derivata
  external derivata
  integer :: i=0
  
  print*,'Starting value='
  read*, x1
! if (abs(x1)< prec) x1=sign(prec,x1)
  func=funzione(x1)
  deriv=derivata(x1) 
!  if (abs(deriv)>1./prec) deriv=sign(1./prec,x1)
  x2=x1-func/deriv

  do while (abs(x2-x1)> prec)
     i=i+1
     x1=x2
     func=funzione(x1)
     deriv=derivata(x1) 
!     if (deriv>1/prec) deriv=sign(1./prec,x1)
     x2=x1-func/deriv
!     if (abs(x2)< prec) x2=sign(prec,x2)

      write(*,'(2x,"x(",i2,")=",2x,f20.13,4x,"|x1-x2|=",&
           & e8.1)') i,x2,abs(x1-x2)

   enddo

   write(*,9010) x2, abs(x2-x1),x2, func

!900 format ("Wrong guessed interval f(",f10.5,")*f(",f10.5,")=",&
!         & f10.5">0")

9010 format (4x,'The root is x=',f16.12,4x,'|x2-x1|=',e8.1,2x,&
          &'f(',f16.12,') =',e8.1)


 
 end program newton

real function funzione (x) 

  real(kind=8) :: x

!  funzione=  cos(x)-log(x)
!  funzione=  x**3+x**2+x+7.
  funzione = x**3+2*x**2+10*x-20
!  funzione=  x**2-4*x+1.
end function funzione


real function derivata (x) 

  real(kind=8) :: x
!  derivata=  -sin(x)-1/x
!  derivata=  3*(x**2)+ 2*x + 1.
!  derivata=  2*x-4.
  derivata=  3*x**2+4*x+10
end function derivata

