program trapezio

implicit none

real(8), parameter :: pi=3.14159265358979d0
integer :: i
real(8) :: a,b,x, prec=1.e-10
external f


write(*,'(30a)') 'left[PI UNITS]='
read*, a
write(*,'(30a)') 'right[PI UNITS]='
read*, b

a=a*pi ; b=b*pi

call int_trap(f,a,b,prec)

end program trapezio


real(8) function f(x)
  real(8) :: x
  f=sin(x)
end function f



subroutine int_trap(func,a,b,prec)

! CALCULATES THE INTEGRAL OF A FUNCTION FUNC
! IN THE INTERVAL [a,b] ITERATING UNTIL THE
! PRECISION PREC IS REACHED
! FORMULA=
! INTEGRAL(N)=0.5*INTEGRAL(N-1)+(1/2**(N-1))*(B-A)*SUM
!
! SUM ADDS ADDITIONAL 2**(N-2) POINTS RELATIVE TO THE N-1
! ITERATION 

  implicit none
  
  integer :: n=1,i,ipoints=2, ninter
  real(8) :: a,b,func,baux,inint
  real(8) :: intnew,intold,sum,prec

  inint=b-a
  intnew=0.5*inint*(func(a)+func(b))
  write(*,900) n,intnew
  baux=inint
  
  do while ((abs(intnew-intold)> prec).or.(n<5)) 

     intold=intnew
     n=n+1
     ninter=2**(n-1)
     baux=baux/2.
     sum=0.  
     do i=1,ninter,+2   ! only the odd i
        ipoints=ipoints+1
        sum=sum+func(a+i*baux)
     enddo
     intnew=0.5d0*intold+(1.d0/real(ninter))*inint*sum
     
     write(*,900) n, intnew, abs(intnew-intold),ipoints
  end do

900 format(2x,i3,2f20.10,i10)

end subroutine int_trap

