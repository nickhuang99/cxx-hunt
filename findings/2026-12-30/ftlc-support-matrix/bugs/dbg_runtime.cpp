#include <type_traits>
#include <cstdio>
int f(double){ return 1; }
auto (*p)(double) -> int = nullptr;
auto (*q)(double) -> int = f;
int main(){
  std::printf("p: ptrfn=%d nullptr=%d  q: ptrfn=%d nullptr=%d\n",
    (int)std::is_same_v<decltype(p), int(*)(double)>, (int)std::is_same_v<decltype(p), std::nullptr_t>,
    (int)std::is_same_v<decltype(q), int(*)(double)>, (int)std::is_same_v<decltype(q), std::nullptr_t>);
  std::printf("q(1.0)=%d p null=%d\n", q(1.0), p==nullptr);
}
