

program kinds

implicit none

integer :: intexp,intkind, realprec, realexp,rekind
integer(kind=8)::  dblint=2
real :: sglreal,sglreal2
real(kind=8)::  dblreal=4.5
real(kind=16) :: triplreal=4.5

write(*,'(5x,a50,i7)') 'Default kind for integer=', kind(1)
write(*,'(5x,a50,i7)') 'Default kind for real=', kind(1.1)
write(*,'(5x,a50,i7)') 'Default kind for character=', kind('a')
write(*,'(5x,a50,i7)') 'Default kind for complex=', kind((1.1,1.3))
write(*,'(5x,a50,i7)') 'Default exp decimal range for integer=', range(1)
write(*,'(5x,a50,i7)') 'Default exp decimal range for real=', range(1.1)
write(*,'(5x,a50,i7)') 'Default decimal precision for real=', precision(1.1)
write(*,'(5x,a50,i7)') 'Default digits in base 2 for integer=', digits(1)
write(*,'(5x,a50,i7)') 'Default mantissa digits for real=', digits(1.1)
write(*,'(5x,a50,i20)') 'Default biggest for integer=', huge(1)
write(*,'(5x,a50,e20.10)') 'Default biggest for real=', huge(1.3)
write(*,'(5x,a50,e20.10)') 'Default lowest positive for real=', tiny(1.1)
write(*,'(5x,a50,i7)') 'Default exp decimal range for integer with kind=8', range(dblint)
write(*,'(5x,a50,i7)') 'Default exp decimal range for real with kind=8', range(dblreal)
write(*,'(5x,a50,i7)') 'Default decimal precision for real with kind=8', precision(dblreal)
write(*,'(5x,a50,i7)') 'Default exp decimal range for real with kind=16', range(triplreal)
write(*,'(5x,a50,i7)') 'Default decimal precision for real with kind=16', precision(triplreal)
write(*,*)
write(*,900)

read(*,*) intexp

intkind=selected_int_kind(intexp)

write(*,901)
read(*,*) realprec, realexp  

rekind=selected_real_kind(realprec,realexp)

write(*,902)intkind,rekind 


900 format(4x,'Max decimal exponent of integer value to be represented:')
901 format(4x,'Precision and max exponent of real value to be represented:')
902 format(4x,'These are the kinds that assure &
     &the ranges and precision requested with the minimum storage. &
    &     INTEGER KIND=',i3,4x,' REAL KIND=',i3)



end program kinds
