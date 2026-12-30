#include <memory>
#include <cstdio>
#include <type_traits>
static void foreign(int** pp){ delete *pp; *pp = new int(21); }
int main(){
  std::unique_ptr<int> up(new int(7));
  {
    std::inout_ptr_t<std::unique_ptr<int>, int*> a(up);
    static_assert(!std::is_copy_constructible_v<decltype(a)>);
    static_assert(!std::is_move_constructible_v<decltype(a)>);
    int** pp = static_cast<int**>(a);
    printf("%d\n", (int)(*pp != nullptr));
    foreign(pp);
  }
  printf("%d %d\n", (int)(up != nullptr), *up);
}
