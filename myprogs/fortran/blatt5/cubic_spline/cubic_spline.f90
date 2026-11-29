
program cubic_spline

! this program reads the n (also not regular) values x(j) y(j) value of a function and 
! the interpolates with a cubic spline on a set of regular npoints   
! input looks like this
! 10                    !n
!0.0  0.5  1.0  1.5  2.0  2.5  3.0  3.5  4.0  4.5    x
!1.0  0.93846981  0.76519769  0.51182767  0.22389078   -0.04838378    -0.26005195  -0.38012774  -0.39714981  -0.32054251   y
!0.0 0.23106043      yp1, ypn


!  1) read the function to be interpolated
!
!  3) set the vectors dp d dm as vectors the tridiagonal system, where
!
!  dp :  dp(1)=0.5 dp(j)=(x(j+1)-x(j))/6    j=2,n-1  
!  d  :  d(1)=1  d(n)=1  d(j)= (x(j+1)-x(j-1)/3   j=2,n-1  
!  dm :  dm(j)=(x(j+1)-x(j))/6   j=1,n-2 dm(n-1)=0.5    
!
!  4) set the right-hand side vector of the tridagonal system b where
!
!  b(1)= 3*(y(2)-y(1)/(x(2)-x(1))**2-yp1/(x(2)-x(1)))     
!  b(j)=(y(j+1)-y(j))/(x(j+1)-x(j))-(y(j)-y(j-1))/(x(j)-x(j-1)) j=2,n-1
!  b(n)= -3*(y(n)-y(n-1)/(x(n)-x(n-1))**2-ypn/(x(n)-x(n-1)))
!
!  5) call the subroutine trid_solve that solve a tridiagonal system
!
!  6) call a routine spline_int that has in input the vectors x(j),y(j), y2(j), 
!  (x(j) also not regular) define the interpolating function given 
!  by exprssion 3.3.3 pag 108 Numerical Recipes
!
!  Comment: The coefficients
!  for y"(1) y"(n) and the values b(1) b(n) are fixed given the values
!  yp1=y'(1)  ypn=y'(n) through expression 3.3.5 pag. 108 Numerical Recipes)
 
  integer :: n, npoints=100 ! npoints= number of points onto which interpolate 
  integer :: j 
  real(8), allocatable, dimension(:) :: b, x, d,dm,dp,y,y2
  real(8) :: yp1,ypn

! read the number of values to be interpolated 
  read*, n 

  allocate(x(n),y(n),y2(n))
  allocate(d(n))
  allocate(dp(n-1),dm(n-1))
  allocate(b(n))

! read the values to be interpolated
  read*, x
  read*, y

! read the values of the first derivatives at j=1 j=n
  read*, yp1,ypn

! set the vectors dp d dm b defining the tridiagonal system
  dp(1)=0.5
  d(1)=1  
  d(n)=1
  dm(n-1)=0.5
  b(1)= 3*( (y(2)-y(1))/(x(2)-x(1))**2 -yp1/(x(2)-x(1))   ) 
  b(n)= -3*(   (y(n)-y(n-1))/(x(n)-x(n-1))**2 -ypn/(x(n)-x(n-1))   )

  do j=2,n-1 
     dp(j)=(x(j+1)-x(j))/6. 
     d(j)= (x(j+1)-x(j-1))/3. 
     dm(j-1)=(x(j)-x(j-1))/6.  
     b(j)=(y(j+1)-y(j))/(x(j+1)-x(j))-(y(j)-y(j-1))/(x(j)-x(j-1))
  enddo

! solve the tridiagonal system
  call trid_solve(n,dp,d,dm,y2,b)


  deallocate(d)
  deallocate(dp,dm)
  deallocate(b)



! interpolate onto a set of npoints
  call spline_int(n,x,y,y2,npoints)

end program cubic_spline


subroutine trid_solve(n,dp,d,dm,x,r)
!based on  D. Greenspan. Introduction to Numerical 
! Analisys and Applications pag. 47-53   
! solves for x a tridiagonal system of order n, 
!whose matrix is defined by the 3 vectors:
! dp= upper diagonal
! d=  diagonal
! dm= lower diagonal
! and
! r right hand side vector 

  implicit none

! input variables
  integer :: n
  real(8), dimension(n),intent(in) :: r,d
  real(8), dimension(n-1),intent(in) :: dm,dp

! output variables
  real(8), dimension(n),intent(out)   :: x 

! dummy variables
  integer :: j
  real(8) :: bet
  real(8), dimension(n-1) :: gam

  x=0. ; gam=0.

! LU (simplified) decomposition for a tridiagonal matrix a
! Here x used temporarily as z. See: 
! D. Greenspan. Introduction to Numerical Analisys and Applications pag. 50-51 

  bet=d(1)

  if (bet==0.) stop 'Algorithm failed: bet=0 at first stage. See Num. Rec. pag. 43' 

  x(1)=r(1)/bet

  do j=2,n
     gam(j-1)=dp(j-1)/bet
     bet=d(j) -dm(j-1)*gam(j-1) 
     if (bet==0.) stop 'Algorithm failed: bet=0. See Num. Rec. pag. 43'
     x(j)=(r(j)-dm(j-1)*x(j-1))/bet
  enddo
  
  do j=n-1,1,-1
     x(j)=x(j)-x(j+1)*gam(j)
  enddo

!test
!!$write(*,*) 'dp'
!!$write(*,'(f10.5)') dp
!!$write(*,*) 'd'
!!$write(*,'(f10.5)') d
!!$write(*,*) 'dm'
!!$write(*,'(f10.5)') dm
!!$write(*,*) 'gam'
!!$write(*,'(f10.5)') gam
!!$write(*,*) 'r'
!!$write(*,'(f10.5)') r
!!$write(*,*) 'x'
!!$write(*,'(f10.5)') x





write(*,'(a50,i10)') 'Solution of the trigonal system of order', n
write(*,'(f10.5)') x

end subroutine trid_solve





subroutine spline_int(n,x,y,y2,npoints)
! cubic spline interpolation onto a set of npoints. Result printed in
! finterp.dat (wth te tabulated data), ready for xmgrace plot
! n = number of tabulated values
! x = tabulated abscissas (also not regular)
! y = tabulated function values
! y2= values of second derivatives in the tab. ascissas
! npoints = number of (regular) points onto which interpolate   
 implicit none

! input variables
  integer, intent(in) :: n, npoints
  real(8), dimension(n), intent(in) :: x,y,y2

! output variables
  real(8), dimension(npoints) :: xtoi,ytoi

! dummy variables
  real(8) :: xinit,xend,step,xact,xj, &
             & xjpo,yj,yjpo,y2j,y2jpo 
  integer :: i,ind
  integer :: indloc
  real(8) :: func
  external func, indloc

open(101,file='finterp.dat')

! build the regular mesh onto which interpolate
 xinit=x(1)
 xend=x(n)
 step=(xend-xinit)/(npoints-1)
 do i=1,npoints
    xtoi(i)=xinit+(i-1)*step
 enddo

 do i=1,npoints
    xact=xtoi(i)
    ind=indloc(n,x,xact)
    xj=x(ind)
    xjpo=x(ind+1)
    yj=y(ind)
    yjpo=y(ind+1)
    y2j=y2(ind)
    y2jpo=y2(ind+1)
    ytoi(i)=func(xj,xjpo,yj,yjpo,y2j,y2jpo,xact)

    write(101,'(2f20.8)') xtoi(i),ytoi(i)
 enddo

 write(101,*)
! write also the original given values
 write(101,'(2f20.8)') (x(i),y(i),i=1,n)



end subroutine spline_int


integer function indloc(n,x,xact)

! Given a non regular set of n increasing values stored in the vector x
! and a generic  xact, it returns the index j such as 
! x(j)<xact< x(j+1)

 implicit none

! input variables
 integer :: n
 real(8) :: xact
 real(8), dimension(n) :: x
 
! dummy variables
 integer :: nfrac,nl,nr 

 if(xact<x(2)) then 
   indloc=1  
   return
else if (xact>=x(n-1))  then 
   indloc=n-1  
   return
else
   nl=1 
   nr=n
   nfrac=(nl+nr)/2

   do while(.not.((xact>=x(nfrac)).and.(xact<x(nfrac+1))))
      if(xact>x(nfrac)) then
         nl=nfrac 
      else
         nr=nfrac
      endif
      nfrac=(nl+nr)/2 
   enddo
endif

indloc=nfrac
end function indloc

  real(8) function func(xj,xjpo,yj,yjpo,y2j,y2jpo,xact)
! Calculates the cubic spline function in the interval 
! defined by the values xj xjpo 
! See Num. Rec. eq. 3.3.3. pag 108
 
    implicit none

! input variables
  real(8) :: xj,xjpo,yj,yjpo,y2j,y2jpo,xact

! dummy variables 
  real(8)  :: cdaux,a,b,c,d 
   
    cdaux=(xjpo-xj)**2
    a=(xact-xjpo)/(xj-xjpo)
    b=1.-a
    c=(1./6.)*(a**3-a)*cdaux
    d=(1./6.)*(b**3-b)*cdaux

    func=a*yj+b*yjpo+c*y2j+d*y2jpo

  end function func
