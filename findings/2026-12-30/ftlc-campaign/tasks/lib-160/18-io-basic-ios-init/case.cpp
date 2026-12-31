#include <iostream>
#include <cstdio>
int main(){
  std::ios_base::Init init;
  std::printf("good=%d\n", (int)std::cout.good());
}
