// error/errno — errno is a modifiable lvalue macro; ERANGE/EDOM/ENOMEM macros from <cerrno> (C++11 [cerrno])
#include <cerrno>
#include <cstdio>
#include <cstdlib>
int main(){
  errno=0;
  (void)std::strtol("99999999999999999999999", nullptr, 10);
  int e1=errno;
  std::printf("erange=%d\n", e1==ERANGE);
  errno=EDOM; std::printf("assign=%d\n", errno==EDOM);
  errno=0; std::printf("cleared=%d\n", errno==0);
  std::printf("macros=%d\n", ENOMEM>0 && EINVAL>0 && EDOM>0 && ERANGE>0);
  return 0;
}
