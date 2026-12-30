// N2249: char16_t and char32_t (C++11)
// Why: C++98 had no portable Unicode character types; C++11 adds distinct
// character types char16_t/char32_t with u"..." / U"..." and u'...' / U'...' literals
// ([lex.string], [basic.fundamental]).
#include <cstdio>
#include <cstddef>
#include <string>
int main(){
  char16_t c = u'A';
  char32_t d = U'\U0001F600';
  const char16_t* s16 = u"h\u00e9";
  const char32_t* s32 = U"\u00e9";
  std::u16string w16 = u"ab";
  std::u32string w32 = U"ab";
  static_assert(sizeof(char16_t) == 2, "char16_t is 2 bytes");
  static_assert(sizeof(char32_t) == 4, "char32_t is 4 bytes");
  static_assert(sizeof(u"A") == 4, "NUL terminated");
  static_assert(sizeof(U"A") == 8, "NUL terminated, 4 bytes each");
  char16_t hi = s16[1];
  std::printf("%u %X %d %d %zu %zu %X %X\n", (unsigned)c, (unsigned)d,
              (int)w16.size(), (int)w32.size(), sizeof(U"hi"), sizeof s32,
              (unsigned)hi, (unsigned)s32[0]);
  return 0;
}
