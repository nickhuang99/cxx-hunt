#include <string>
#include <cstdio>
int main(){
  std::string s = "abc";
  s.reserve(16);
  printf("%zu\n", s.capacity() >= 16 ? (size_t)1 : (size_t)0);
  // P2870R3: the no-argument overload was removed in C++26 (valid in C++20/23)
  s.reserve();
  printf("cap=%zu\n", s.capacity());
}
