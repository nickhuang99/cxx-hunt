// memory/unique ptr/swap2 — std::swap(std::unique_ptr) (C++11 [unique.ptr.special])
#include <memory>
#include <cstdio>
#include <utility>
int main(){
  std::unique_ptr<int> a(new int(1)), b(new int(2));
  std::swap(a,b);
  std::printf("a=%d b=%d\n", *a, *b);
  using std::swap; swap(a,b);
  std::printf("back=%d\n", *a);
  std::unique_ptr<int> n; std::swap(a,n);
  std::printf("null=%d a_null=%d\n", n!=nullptr, (int)(a==nullptr));
  return 0;
}
