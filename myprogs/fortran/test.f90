program primes

integer :: i,j,limit


write(*,*) 'prime numbers under which number?'
read(*,*) limit 

do i= 1,limit

do j= 1, i

! write(*,*) i,j, mod(i,j)

   if (mod(i,j)== 0.and.j.ne.1.and.j.ne.i) exit

   if (j== i-1.or.i==1) write(*,*) i

enddo

enddo
end program primes
