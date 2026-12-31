#include <cstdio>
#include <stacktrace>
int main(){
#ifdef __cpp_lib_stacktrace
  std::printf("macro=%ld size=%d\n", (long)__cpp_lib_stacktrace, (int)std::stacktrace{}.size());
#else
  std::printf("no-macro size=%d\n", (int)std::stacktrace{}.size());
#endif
}
