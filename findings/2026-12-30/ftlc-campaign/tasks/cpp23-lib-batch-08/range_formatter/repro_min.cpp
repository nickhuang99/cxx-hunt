#include <format>
#include <cstdio>
struct NotFmt { int x = 1; };
int main(){
  std::printf("begin\n");
  std::range_formatter<NotFmt> rf;          // ill-formed: NotFmt not formattable
  std::range_formatter<const int> rf2;      // ill-formed: remove_cvref_t<T> != T
  (void)rf; (void)rf2;
  std::printf("accepted\n");
}
