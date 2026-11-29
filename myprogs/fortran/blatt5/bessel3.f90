



program bessel3



! 1) take in input a value of n and x 
! 2) compute the Bessel function J(n,x), using 
! the downward  recursive relation
! J(i-1,x)=(2.*i/x)*J(i,x) -J(i+1,x) (Miller algorithm)
! See  Num. Rec. pag.228  

  implicit none

  integer::  ndec, n, i, acc=10   
  real(8) :: a,b=1.,c=0., r, max=1.e+10 , x, bessel=0. 
  real(8) :: bes_dec
  external bes_dec

  print*, 'n?'
  read*, n
  print*, 'x?'
  read*, x
  
  if (x==0.)  then
     if (n/=0) then 
        bessel=0. 
       write(*,'("J(",i4,f6.3,")=", f15.10)') n,x, bessel
       stop
    else 
       x=1./max
    endif
 endif

   ndec=99

!   a= J(i-1)  b=J(i)  c= J(i+1)

   do i=ndec,1,-1

      if (abs(b)>=max) then 
         c=c/max   
         b=b/max 
         r=r/max 
         bessel=bessel/max 
      endif

     if (i==n) bessel=b    !save the not-normalized value at desired n
     r=r-(real(mod(i,2))-1.)*b  

     a = bes_dec(i,b,c,x)     ! compute J(i-1)
     c=b
     b=a
  enddo


   r=2.*r 

   r=r+a 
   if (n==0) bessel=a 

   bessel=bessel/r      ! renormalize

   write(*,'("J(",i4,f6.3,")=", f15.10)') n,x, bessel
   
   end program bessel3
   


   real(8) function bes_dec(ndec,b,c,x)
  
     implicit none
     integer :: ndec
     real(8) :: b, c, x
     
     bes_dec=(2.*ndec/x)*b-c
   end function bes_dec
