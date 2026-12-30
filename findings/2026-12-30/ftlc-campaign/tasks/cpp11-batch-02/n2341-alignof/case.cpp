// N2341 alignof — case.cpp (-std=c++11 -O0)
#include <cstdio>
#include <cstddef>
#include <type_traits>

struct S { char c; int i; double d; };
struct alignas(32) Aligned { char c; };
struct Empty {};

int main() {
  printf("int=%zu but_alignof=%zu\n", sizeof(int), alignof(int));
  printf("S=%zu alignof(S)=%zu\n", sizeof(S), alignof(S));
  printf("Aligned=%zu alignof(Aligned)=%zu\n", sizeof(Aligned), alignof(Aligned));
  printf("char=%zu double=%zu ptr=%zu empty=%zu\n",
         alignof(char), alignof(double), alignof(void*), alignof(Empty));
  printf("arr=%zu arr2d=%zu\n", alignof(int[10]), alignof(char[3][7]));
  printf("alof=%zu,%zu,%zu\n",
         (size_t)std::alignment_of<S>::value,
         (size_t)std::alignment_of<Aligned>::value,
         (size_t)std::alignment_of<char>::value);
  return 0;
}
