// header/cstddef — <cstddef>: size_t/pdiff_t/nullptr_t/max_align_t/offsetof (C++11)
#include <cstddef>
#include <cstdio>
struct S { char a; int b; };
int main(){
  std::printf("sz=%zu pd=%zu np=%zu off=%zu\n", sizeof(std::size_t), sizeof(std::ptrdiff_t), sizeof(std::nullptr_t), offsetof(S,b));
  std::printf("maxalign=%zu byte=%d\n", alignof(std::max_align_t), (int)sizeof(std::max_align_t)>=8);
  std::nullptr_t np=nullptr; std::printf("null=%d\n", np==nullptr);
  return 0;
}
