#include <stdio.h>

int main(){
  int c,c2,nc,nl,nw;

  nc=nl=nw=0 ;
 
  c2=getchar();
  nc++; 

  if  ((c2!=' ')&&(c2!='\n')&&(c2!='\t')) nw++;
    
  while((c=getchar())!= EOF){nc++ ;

  if(((c2==' ')||(c2=='\n')||(c2=='\t')) &&  
      ((c!=' ')&&(c!='\n')&&(c!='\t'))) nw++;

  if(c=='\n') nl++;  
  
  c2=c; 
  }

  printf("nl=%d nw=%d nc=%d\n",nl,nw,nc);
  return 0;
}

