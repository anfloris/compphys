 program fac

    implicit none

    integer(kind=8) :: a 
    integer(kind=8) :: factorial   
    integer :: b 
    write(*,*) 'Insert a non negative integer number:' 
    read(*,*) b
    a=factorial(b) 
    write(*,'("the factorial is =",i20)') a  


  end program fac


  integer(kind=8) recursive function factorial(n) 

    implicit none
  
    integer :: n

    if (n/=0) then
       factorial=real(n)*factorial(n-1) 
    else 
       factorial=1  
    endif
  end function factorial
