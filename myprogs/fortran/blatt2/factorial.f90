  program fac

    implicit none

    real(kind=16) :: a 
    real(kind=16) :: factorial
    external factorial   
    integer :: n 
    write(*,*) 'Insert a non negative integer number:' 
    read(*,*) n
    a=factorial(n) 
    write(*,'(2x,i4,"!=",f40.0)') n,a  


  end program fac


  real(kind=16) recursive function factorial(n) 

    implicit none
  
    integer :: n

    if (n/=0.) then
       factorial=real(n)*factorial(n-1) 
    else 
       factorial=1.  
    endif
  end function factorial
