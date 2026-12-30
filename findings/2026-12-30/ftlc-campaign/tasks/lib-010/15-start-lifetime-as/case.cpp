#include <memory>
#include <cstdio>
int main(){ alignas(int) unsigned char buf[sizeof(int)] = {1,0,0,0};
  int *p = std::start_lifetime_as<int>(buf);
  printf("%d\n", *p); }
