#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>
int main(int argc,char**argv){
  int N=200; struct timespec a,b; clock_gettime(CLOCK_MONOTONIC,&a);
  for(int i=0;i<N;i++){ pid_t p=fork(); if(p==0){ execl(argv[1],argv[1],(char*)0); _exit(127);} int st; waitpid(p,&st,0); }
  clock_gettime(CLOCK_MONOTONIC,&b);
  double ms=((b.tv_sec-a.tv_sec)*1e3+(b.tv_nsec-a.tv_nsec)/1e6)/N;
  printf("%-14s %.3f ms/exec\n", argv[1], ms); return 0;
}
