// N1653: C99 preprocessor support in C++11
// Why: C++11 imports C99 variadic macros (__VA_ARGS__, #/## over them) so C-style
// logging macros can forward a variable number of arguments; [cpp.replace] / [cpp.variadic].
// cppreference: /cpp/preprocessor/replace (C99 variadic macros, since C++11)
#include <cstdio>
#include <cstring>
#define LOG(fmt, ...) std::printf(fmt, __VA_ARGS__)
#define STR(...) #__VA_ARGS__
#define CAT(a, b) a##b
#define NARG(a, ...) 1 + sizeof(#__VA_ARGS__)
#define CNT(...) std::printf("cnt=%s\n", #__VA_ARGS__)
int main(){
  LOG("%d %s %.1f\n", 42, "va", 2.5);
  const char* s = STR(a, b, c);
  std::printf("str=%s len=%zu\n", s, std::strlen(s));
  int CAT(my, var) = 7;
  std::printf("cat=%d n=%d\n", myvar, NARG(0, 1,2,3,4));
  CNT(a, b, c, d);
  return 0;
}
