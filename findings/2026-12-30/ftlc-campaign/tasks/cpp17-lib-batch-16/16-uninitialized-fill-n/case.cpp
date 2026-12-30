// std::uninitialized_fill_n (C++17 overload (2) with ExecutionPolicy; <memory>)
// why: constructs count objects in raw storage; C++17 added the execution-policy overload.
#include <memory>
#include <new>
#include <string>
#include <cstdio>
#include <type_traits>
int main() {
  // 1) trivial type in raw storage
  void* raw = ::operator new(sizeof(int) * 3);
  int* p = static_cast<int*>(raw);
  int* end = std::uninitialized_fill_n(p, 3, 7);
  printf("triv %d %d %d end_ok=%d\n", p[0], p[1], p[2], (end == p + 3) ? 1 : 0);
  ::operator delete(raw);
  // 2) non-trivial type: proper construction + destruction
  void* raw2 = ::operator new(sizeof(std::string) * 2);
  std::string* s = static_cast<std::string*>(raw2);
  std::uninitialized_fill_n(s, 2, std::string("abc"));
  printf("nontriv %zu %zu %s\n", s[0].size(), s[1].size(), s[1].c_str());
  for (int i = 0; i < 2; ++i) s[i].~basic_string();
  ::operator delete(raw2);
  // 3) count == 0 returns first
  int* q = static_cast<int*>(::operator new(sizeof(int)));
  printf("zero=%d\n", (std::uninitialized_fill_n(q, 0, 5) == q) ? 1 : 0);
  ::operator delete(q);
  return 0;
}
