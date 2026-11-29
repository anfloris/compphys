
program derivatives

! this program performs the numerical derivatives with the
! forward,3,5 points formulas, as function of the interval h.
! For each formula, there is an optimal h

  implicit none
  real(8), parameter :: pi=3.14159265358979d0
  integer :: n=16 
  integer :: i
  real(8) :: f,fp2p,fp3p,fp5p, h, f2,f3,f5,xval,err2,err3,err5
  external f,fp2p,fp3p,fp5p

  write(*,*) 'Insert x value:'
  read(*,*) xval
!test
  write(*,'("#",1x,a13,2x,f12.9)') 'exact value',-sin(xval)
 write(*,'("#",1x,a5,3(9x,a5))') 'h','fp2p','fp3p','fp5p' 

  do i=1,n
     h= 1.d0/(10.**i)
!!$     f2= fp2p(f,pi/2.,h)
!!$     f3= fp3p(f,pi/2.,h)
!!$     f5= fp5p(f,pi/2.,h)    
     f2= fp2p(f,xval,h)
     f3= fp3p(f,xval,h)
     f5= fp5p(f,xval,h)
     err2= abs(f2-(-sin(xval)))
     err3=abs(f3-(-sin(xval)))
     err5= abs(f5-(-sin(xval)))   
     write(*,'(e10.1,3f14.9,3e14.3)') h, f2,f3,f5,err2,err3,err5 
  enddo



end program derivatives

!---------------------------------
real(8) function f (x)
  real(kind=8) :: x
  f=  cos(x)
end function f
!---------------------------------
real(8) function fp2p (f,x,h)
  real(kind=8) :: x,h,f
  fp2p=  (f(x+h)- f(x))/h
end function fp2p
!---------------------------------
real(8) function fp3p (f,x,h)
  real(kind=8) :: x,h,f
  fp3p=  (f(x+h)- f(x-h))/(2.*h)
end function fp3p
!---------------------------------
real(8) function fp5p (f,x,h)
  real(kind=8) :: x,h,f
  fp5p=  ( f(x-2.*h)- 8.*f(x-h)+8.*f(x+h) -f(x+2.*h))/(12.*h)
end function fp5p
