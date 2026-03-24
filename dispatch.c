#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include "try.h"

int main(int argc, char** argv){
  char* programs[] = {"./add", "./sub", "./mult", "./div"};

  pid_t pids[4];
  int fd_in[4][2];
  int fd_out[4][2];

  for(int i = 0; i < 4; i++){
    try(pipe(fd_in[i]));
    try(pipe(fd_out[i]));
    switch(pids[i] = fork()){
      case 0:
        try(close(fd_in[i][1]));
        try(close(fd_out[i][0]));
        dup2(fd_in[i][0], STDIN_FILENO);
        dup2(fd_out[i][1], STDOUT_FILENO);
        try(close(fd_in[i][0]));
        try(close(fd_out[i][1]));
        execlp(programs[i], programs[i], NULL);

      default:
        try(close(fd_in[i][0]));
        try(close(fd_out[i][1]));
    }
  }

  char buffer[BUFSIZ];
  char program[BUFSIZ];
  int a, b;
  ssize_t r;
  while(fgets(buffer, BUFSIZ, stdin)){
    if(sscanf(buffer, "%s %d %d", program, &a, &b) == 3){
      if(strcmp("add", program) == 0){
        dprintf(fd_in[0][1], "%d %d\n", a, b);
        r = read(fd_out[0][0], program, BUFSIZ);
      }
      else if(strcmp("sub", program) == 0){
        dprintf(fd_in[1][1], "%d %d\n", a, b);
        r = read(fd_out[1][0], program, BUFSIZ);
      }
      else if(strcmp("mult", program) == 0){
        dprintf(fd_in[2][1], "%d %d\n", a, b);
        r = read(fd_out[2][0], program, BUFSIZ);
      }
      else if(strcmp("div", program) == 0){
        dprintf(fd_in[3][1], "%d %d\n", a, b);
        r = read(fd_out[3][0], program, BUFSIZ);
      }
      write(1, program, r);
    }
  }
  return 0;
}