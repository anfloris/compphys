program trapezio2

implicit none

real(8), parameter :: pi=3.14159265358979d0
integer, parameter :: npt=100

integer :: i
real(8) :: a,b
real(8), dimension(npt) :: x,f  
real(8) :: integral

a= 0.
b= pi

do i=1,npt
x(i)=a+(b-a)*real(i-1)/real(npt-1)
enddo

f=sin(x)

!TRAPEZIO RULE 
integral=(x(2)-x(1))*(sum(f(2:npt-1))+0.5*(f(1)+f(npt)))
print*, integral


end program trapezio2

