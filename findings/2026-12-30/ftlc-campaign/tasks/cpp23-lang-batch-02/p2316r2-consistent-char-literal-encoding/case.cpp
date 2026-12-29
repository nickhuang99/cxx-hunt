// P2316R2: consistent character literal encoding
// Ordinary character literals and their escapes must agree inside #if and at runtime.
#if 'a' != 97
#error "'a' != 97"
#endif
#if 'a' != '\x61'
#error "'a' != '\\x61'"
#endif
#if '\x7f' <= 0
#error "ordinary char must be non-negative in C++23 (consistent encoding)"
#endif
#if 'A' + 1 != 'B'
#error "basic execution character set not ordered"
#endif
int main() {
  constexpr char a = 'a';
  static_assert(a == 97, "literal encoding");
  return (a == '\x61' && '0' == 48 && '9' == 57) ? 0 : 1;
}
