program fixed_point


  integer ::  i=0
  real(kind=8) :: a, x=1., x2=2., prec=1.e-6 

 
  write(*,'("Insert the value of a:")')

  read*, a  

  write(*,'(2x,a3,f20.6)') 'a=', a

 
do  while(abs(x2-x)> prec)
   i=i+1
    x2=x 
    x=0.5*(x+a/x) 

     write(*,900) i,x

 enddo


  write(*,'("square root of a=",f13.5,2x,"is",2x,f20.6)') a,x


900 format(3x,"x(",i2,")=",2x,f20.7)


end program fixed_point
