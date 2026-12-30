// utility/program/sig atomic t — std::sig_atomic_t / SIG_ATOMIC_MIN..MAX (C++11 [csignal])
#include <csignal>
#include <cstdio>
#include <climits>
static volatile std::sig_atomic_t flag=0;
static void h(int){ flag=1; }
int main(){
  std::signal(SIGINT, h);
  std::raise(SIGINT);
  std::printf("flag=%d sz_pos=%d\n", (int)flag, (int)sizeof(std::sig_atomic_t)>0);
  return 0;
}
