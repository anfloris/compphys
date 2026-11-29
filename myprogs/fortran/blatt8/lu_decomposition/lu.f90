
program lu

! this program solve a linear system of order n and calculates the 
! inverse of a matrix using the LU decomposition  
! input looks like this
!sys=T           ! if true solve the linear system       
!inv=T           ! if true calculate the inverse 
!2               ! order of the matrix 
!0.0003    1.566 ! matrix values
!0.3454 -2.436
!1.569 1.018     ! b vector

implicit none
 
  integer :: n 
  integer :: i,j 
  integer, allocatable, dimension(:) :: indperm
  real(8), allocatable, dimension(:,:) :: a,lmat,umat
  real(8), allocatable, dimension(:) :: b,x
  logical :: sys, inv

  read(*,'(4x,l1)') sys     ! if true solve the linear system
  read(*,'(4x,l1)') inv     ! if true calculate the inverse 

  if ((.not.sys).and. (.not.inv)) stop 'Nothing to do'

! read the order of the matrix 
  read*, n 

  allocate(a(n,n),lmat(n,n),umat(n,n))   
  allocate(indperm(n))

! read matrix values

  do i=1,n
     read*, a(i,:)
  enddo

!  implicit pivoting

  call implicit_piv(n,a,indperm)

! perform the LU decomposition

  call ludec(n,a,lmat,umat)

! calculate the inverse of the matrix

  if (inv) call inverse(n,lmat,umat,a,indperm)

  if (sys) then
  allocate(b(n))
  allocate(x(n))

! read b vector values

  read*, b

  call forw_back_sub(n,lmat,umat,x,b,indperm)

  write(*,'(a30)')  'Solution of the system:'
  write(*,'(30f10.5)') x 
endif

end program lu

!-----------------------------------------------
  subroutine implicit_piv(n,a,indperm)

! This routines rescales each row of the matrix a 
! with the maximum of the abs values of the row (implicit pivoting). 
! Then a partial pivoting is performed
! i.e. (only) the rows of the scaled
! matrix are permuted it in order to have 
! in the diagonal the biggest pivot
! . See for example 
! Conte-DeBoor-\ Elementary Numerical Analysis - An Algorithmic Approach, 3Rd pag 157. 
! Or Numerical Recipes pag. 30 and 38


    implicit none

  integer :: n,pivot
  integer :: i,j ,i2, tempind
  real(8), dimension(n,n) :: a, a_aux
  integer, dimension(n) :: indperm 
  real(8) :: auxmax,max
  real(8), dimension(n) :: temp

    ! rescaling
  a_aux=abs(a)

! check if the matrix is singular (zero column vectors)
 do j=1,n
        max=maxval(a_aux(:,j)) 
       if (max==0.) stop 'Singular matrix' 
  enddo

  do i=1,n
        max=maxval(a_aux(i,:)) 
! check if the matrix is singular (zero row vectors)
       if (max==0.) stop 'Singular matrix' 
        a_aux(i,:)=a_aux(i,:)/max
  enddo

  write(*,'(a20)') 'scaled matrix a_aux'
  do i=1,n
     write(*,'(30f10.5)') a_aux(i,:)
  enddo

! permuting to find the best pivot 
!and keeping track of the permutations
  do j=1,n
     indperm(j)=j
  enddo

  do j=1,n
     auxmax=a_aux(j,j)
     pivot=j
     do i=j+1,n
        if (a_aux(i,j)> auxmax) then
           auxmax=a_aux(i,j) 
           pivot=i
        endif
     enddo

     if (pivot.ne.j) then
        temp=a_aux(j,:)   
        a_aux(j,:)=a_aux(pivot,:)
        a_aux(pivot,:)=temp
        temp=a(j,:)
        a(j,:)=a(pivot,:)
        a(pivot,:)=temp
        tempind=indperm(j)
        indperm(j)=pivot  
        indperm(pivot)=tempind 
     endif

       

!     test
!!$     write(*,'(30i6)') indperm 
!!$       write(*,'(a30)') 'permuted matrix a_aux'
!!$       do i2=1,n
!!$          write(*,'(30f10.5)') a_aux(i2,:) 
!!$      enddo



   enddo

   write(*,'(a30)') 'permuted matrix a'
  do i=1,n
     write(*,'(30f10.5)') a(i,:)
  enddo
  write(*,'(a30)') 'indperm'
  write(*,'(20i6)') indperm
 
end subroutine implicit_piv

!-----------------------------------------------


subroutine ludec(n,a,lmat,umat)
! based on  Numerical Recipes pag. 34-42   
! perform the LU decomposition of a system of order n, 
! using the Crout's algorithm with the partial implicit
! pivoting
! a : imput matrix
! lmat: lower triangular matrix
! umat: upper triangular matrix
  implicit none
  integer :: n
  integer :: i,j 
  real(8), dimension(n,n) :: a, lmat,umat,atest
  integer, dimension(n) :: indperm 
  real(8) :: somma

  lmat=0.
  umat=0.

  do j=1,n
     lmat(j,j)=1.
  enddo

  ! main loop on columns
  do j=1,n

! formula 2.3.12 Numerical Recipes pag. 36
     do i=1,j
        somma=dot_product(lmat(i,1:i-1),umat(1:i-1,j))
        umat(i,j) = a(i,j) - somma
     enddo
! formula 2.3.13 Numerical Recipes pag. 36
     do i=j+1,n
        somma=dot_product(lmat(i,1:j-1),umat(1:j-1,j))
        lmat(i,j) = (a(i,j) - somma)/umat(j,j)
     enddo
  enddo

 
  
  write(*,'(a20)') 'lmat'
  do i=1,n
     write(*,'(30f10.5)') lmat(i,:)
  enddo


  write(*,'(a20)') 'umat'
  do i=1,n
     write(*,'(30f10.5)') umat(i,:)
  enddo

! just a test to see if LU=PA P=permutation
  atest=matmul(lmat,umat)
  write(*,'(a50)') 'product triangular matrices = permuted a'
  do i=1,n
     write(*,'(30f10.5)') atest(i,:)
  enddo

end subroutine ludec

!-----------------------------------------------



subroutine inverse(n,lmat,umat,a,indperm)

! This routine finds the inverse of a matrix a. It exploits
! the LU decmposition. It solves n linear systems
! A(x_n)=(LU)(x_n)=b_n where x_n are the columns of the inverse matrix
! and b_n are the columns of the identity matrix 
! The values in the b vectors are permuted according to the permutation
! done in th matrix a

  integer :: n
  integer :: i,j 
  real(8), dimension(n,n) :: lmat,umat,a,idmat,invmat,invtest,a_orig
  real(8) :: somma, tol=1.d-4
  integer, dimension(n) :: indperm 

  idmat=0.


! setting the identity matrix
  do i=1,n
     idmat(i,i)=1.   
  enddo

! solving the linear sytem for each x=invmat(:,j) and b=idmat(:,j)
  
  do j=1,n
     call forw_back_sub(n,lmat,umat,invmat(:,j),idmat(:,j),indperm) 
  enddo



  ! check
  do i=1,n
     a_orig(indperm(i),:) =a(i,:) 
  enddo
  write(*,'(a30)') 'should be the original a:'
  do i=1,n
     write(*,'(30f10.5)') a_orig(i,:)
  enddo

 write(*,'(a30)') 'Inverse matrix:'
  do i=1,n
     write(*,'(30f10.5)') invmat(i,:)
  enddo

 invtest=matmul(a_orig,invmat)

 write(*,'(a30)') 'should be the Identity Matrix:'
  do i=1,n
     write(*,'(30f10.5)') invtest(i,:)
  enddo



  do i=1,n
     do j=1,n
        if (     (i==j).and.(  (abs(invtest(i,j))-1.)> tol )    ) then 
           stop 'Wrong inverse matrix'
        else 
            if ( (i.ne.j).and.((abs(invtest(i,j)))> tol )    ) &
                & stop 'Wrong inverse matrix'
        endif

     enddo
  enddo


end subroutine inverse


!-----------------------------------------------

subroutine forw_back_sub(n,lmat,umat,x,b,indperm)
  integer :: n
  integer :: i,j 
  real(8), dimension(n,n) :: a, lmat,umat
  real(8), dimension(n) :: x, b, bperm
  real(8), dimension(n) :: y
  integer, dimension(n) :: indperm 

! permute the b values according to the pivoting!
  do i=1,n
     bperm(i)= b(indperm(i))
  enddo

  !test
!  write(*,'(a30)')  'b:'
!  write(*,'(30f10.5)') b
!write(*,'(a30)')  'Permuted b:'
!write(*,'(30f10.5)') bperm
!write(*,'(30i6)') indperm 




  ! forward substitution  Ly=b formula 2.3.6 Numerical Recipes pag. 35
  y(1)=bperm(1)/lmat(1,1)

  do i=2,n
     somma=dot_product(lmat(i,1:i-1),y(1:i-1))
     y(i)= (bperm(i)-somma)/lmat(i,i)
  enddo

  ! backward substitution   Ux=y  formula 2.3.7 Numerical Recipes pag. 35

  x(n) = y(n)/umat(n,n)
  do i=n-1,1,-1
     somma=dot_product(umat(i,i+1:n),x(i+1:n))
     x(i)=(y(i)-somma)/umat(i,i)
  enddo


end subroutine forw_back_sub
!-----------------------------------------------






