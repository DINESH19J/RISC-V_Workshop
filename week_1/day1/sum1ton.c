#include <stdio.h>

int main(){

  int i, sum=0, n=10;      /* n=100 used for the native gcc run */
  for(i=1;i<=n;i++)
  sum = sum + i;
  printf("Sum from 1 to %d is %d \n",n,sum);
  return 0;

}
