#include <random>
#include <cstdio>
int main(){
  std::random_device a;
  std::random_device b(a); // must be a compile error per [rand.device]
  std::random_device c; c = a; // must be a compile error
  std::printf("copied %u %u\n", b(), c());
  return 0;
}
