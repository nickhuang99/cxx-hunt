// utility/variadic/va copy — va_copy (C++11 [cstdarg])
#include <cstdarg>
#include <cstdio>
static int sum2(int n, ...){
  va_list a; va_start(a,n);
  va_list b; va_copy(b,a);
  int s1=0, s2=0;
  for(int i=0;i<n;i++) s1 += va_arg(a,int);
  for(int i=0;i<n;i++) s2 += va_arg(b,int);
  va_end(b); va_end(a);
  return s1 + s2*100;
}
int main(){
  std::printf("r=%d\n", sum2(3, 1, 2, 3));
  return 0;
}
