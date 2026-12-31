#include <cstdio>
#include <debugging>
int main(){
#ifdef __cpp_lib_debugging
  std::printf("macro=%ld present=%d\n", (long)__cpp_lib_debugging, (int)std::is_debugger_present());
#else
  std::printf("no-macro present=%d\n", (int)std::is_debugger_present());
#endif
}
