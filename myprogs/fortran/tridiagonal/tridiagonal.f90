
program cubic_spline


 
  integer :: n
  integer :: i,j 
  real(8), allocatable, dimension(:) :: b, x, d,dm,dp


  read*, n

  allocate(d(n))
  allocate(dp(n-1),dm(n-1))
  allocate(b(n),x(n))


     read(*,*) dp
     read(*,*) d
     read(*,*) dm


  read(*,*) b


  call trid_solve(n,dp,d,dm,x,b)

end program cubic_spline






subroutine trid_solve(n,dp,d,dm,x,r)

  implicit none

! input variables
  integer :: n
  real(8), dimension(n) :: r,d
  real(8), dimension(n-1) :: dm,dp

! output variables
  real(8), dimension(n)   :: x 

! dummy variables
  integer :: j,i
  real(8), dimension(n)   :: l,z,bet 
  real(8), dimension(n-1) :: gam

  x=0. ;  l=0. ; gam=0. ; z=0. ; bet=0. 



! LU (simplified) decomposition for a tridiagonal matrix a

  bet(1)=d(1)

  do j=1,n-1
     gam(j)=dp(j)/bet(j)
     bet(j+1)=d(j+1) -dm(j)*gam(j) 
  enddo


  z(1)=r(1)/bet(1)

  do j=2,n
     z(j)=(r(j)-dm(j-1)*z(j-1))/bet(j)
  enddo



  x(n)=z(n)

  do j=n-1,1,-1
     x(j)=z(j)-x(j+1)*gam(j)
  enddo

write(*,'(a50,i6)') 'Solution of the trigonal system of order', n
write(*,'(f10.5)') x

end subroutine trid_solve
