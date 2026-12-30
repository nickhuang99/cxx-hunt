#include <text_encoding>
#include <cstdio>
int main(){
  constexpr std::text_encoding lit = std::text_encoding::literal();
  static_assert(lit.mib() != std::text_encoding::other && lit.mib() != std::text_encoding::unknown);
  static_assert(lit == std::text_encoding::literal());
  constexpr std::text_encoding ascii = std::text_encoding::id::ASCII;
  constexpr std::text_encoding utf8 = std::text_encoding::id::UTF8;
  std::printf("mib=%d name=%s ascii=%d utf8=%d neq=%d\n", (int)lit.mib(), lit.name(), (int)ascii.mib(), (int)utf8.mib(), (int)(lit != ascii));
}
