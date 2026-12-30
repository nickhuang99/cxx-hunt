// utility/program/ Exit — std::_Exit: terminate without flushing streams/atexit (C++11 [cstdlib])
#include <cstdlib>
#include <cstdio>
int main(){
  std::printf("buffered-line\n");   // may or may not be flushed by _Exit
  std::fputs("unflushed", stderr);
  std::_Exit(3);
  std::printf("never\n");
  return 0;
}
