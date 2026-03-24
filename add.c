#include <stdio.h>
#include <stdlib.h>


int main(int argc, char** argv){
  char buffer[BUFSIZ];
  int a, b;

  while(fgets(buffer, BUFSIZ, stdin)){
    if(sscanf(buffer, "%d %d", &a, &b) == 2){
      printf("%d", a + b);
      fflush(stdout);
    }else{
      printf("saisi incorrect");
      fflush(stdout);
    }
  }
  return 0;
}