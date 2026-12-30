// negative: list(1, 2, 3) has no viable guide/constructor in any of the three (gcc/clang/ftlc all reject)
#include <list>
int main() { std::list l(1, 2, 3); (void)l; return 0; }
