// negative probe: a DISABLED formatter specialization must be complete but
// not default/copy/move-constructible nor copy/move-assignable ([format.formatter.spec]/1).
#include <format>
#include <type_traits>
#include <cstdio>
struct NoFmt { int v; };
int main() {
  printf("dc=%d cc=%d mc=%d ca=%d ma=%d\n",
    (int)std::is_default_constructible_v<std::formatter<NoFmt>>,
    (int)std::is_copy_constructible_v<std::formatter<NoFmt>>,
    (int)std::is_move_constructible_v<std::formatter<NoFmt>>,
    (int)std::is_copy_assignable_v<std::formatter<NoFmt>>,
    (int)std::is_move_assignable_v<std::formatter<NoFmt>>);
  return 0;
}
