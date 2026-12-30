#include <type_traits>
#include <cstdio>
struct A { int a; };
struct B { int b; };
int main(){
  printf("%d %d %d %d %d\n",
         (int)std::is_same_v<std::common_reference_t<int&, const int&>, const int&>,
         (int)std::is_same_v<std::common_reference_t<int, double>, double>,
         (int)std::is_same_v<std::common_reference_t<int&, int&&>, const int&>,
         (int)std::is_same_v<std::common_reference_t<int, long>, long>,
         (int)std::is_same_v<std::common_reference_t<const int&, int&>, const int&>);
  using R = std::common_reference_t<A, B>;   // 无公共引用类型 → 应为替换失败（gcc/clang 拒绝）
  printf("bad_common_reference=%zu\n", sizeof(R));
}
