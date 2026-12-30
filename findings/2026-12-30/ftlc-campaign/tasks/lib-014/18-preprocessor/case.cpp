#include <cstdio>
#define CAT(a, b) a##b
#define STR(x) #x
#define FLAG 2
int main(){
  int CAT(my, var) = 5;
#if __has_include(<spanstream>)
  int hi = 1;
#else
  int hi = 0;
#endif
#ifdef NOPE
  int pick = 0;
#elifdef FLAG
  int pick = 1;
#else
  int pick = 2;
#endif
#if FLAG > 1 && defined(FLAG)
  int cmp = 7;
#else
  int cmp = 0;
#endif
  printf("%d %s %d %d %d %d\n", myvar, STR(a+b), hi, pick, cmp, __LINE__ > 0 ? 1 : 0); }
