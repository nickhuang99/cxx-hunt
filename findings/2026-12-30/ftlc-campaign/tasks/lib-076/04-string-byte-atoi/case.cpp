// string/byte/atoi — std::atoi / atol / atoll (C++11 [cstdlib])
#include <cstdlib>
#include <cstdio>
int main(){
  std::printf("a=%d b=%d c=%d d=%d\n", std::atoi("42"), std::atoi("  -17xyz"), std::atoi("abc"), std::atoi("2147483647"));
  std::printf("l=%ld ll=%lld seven=%d\n", std::atol("-5"), std::atoll("9000000000"), std::atoi("007"));
  return 0;
}
