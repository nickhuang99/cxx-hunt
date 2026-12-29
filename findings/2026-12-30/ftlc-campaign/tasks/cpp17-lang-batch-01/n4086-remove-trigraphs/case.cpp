// N4086: Removing trigraphs (C++17)
// [lex.pptoken] / [diff.cpp14.lex]: trigraph sequences are no longer replaced in C++17.
// All nine ??x sequences must stay as written inside a string literal.
#include <cstdio>
#include <cstring>
int main(){
  const char s[] = "??=??/??'??(??)??!??<??>??-";
  std::printf("%s len=%zu\n", s, std::strlen(s));
  return std::strlen(s) == 27 ? 0 : 1;
}
