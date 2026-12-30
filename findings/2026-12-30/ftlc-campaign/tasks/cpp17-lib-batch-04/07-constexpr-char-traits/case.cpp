// P0426R1 constexpr std::char_traits (length/compare/find/eq/lt/to_* are constexpr in C++17)
#include <string>
#include <cstdio>
static_assert(std::char_traits<char>::length("hello") == 5, "length");
static_assert(std::char_traits<char>::compare("ab", "ac", 2) < 0, "compare");
static_assert(std::char_traits<char>::compare("abc", "abc", 3) == 0, "compare eq");
static_assert(std::char_traits<char>::eq('a', 'a'), "eq");
static_assert(std::char_traits<char>::lt('a', 'b'), "lt");
static_assert(std::char_traits<char>::find("abcabc", 6, 'z') == nullptr, "find-null");
static_assert(std::char_traits<char>::to_int_type('A') == 'A', "to_int_type");
static_assert(std::char_traits<char>::to_char_type('A') == 'A', "to_char_type");
static_assert(std::char_traits<wchar_t>::length(L"wide") == 4, "wlen");
static_assert(std::char_traits<char16_t>::length(u"u16") == 3, "u16len");
static_assert(std::char_traits<char32_t>::length(U"u32x") == 4, "u32len");
constexpr bool find_in_string() {
  const char s[] = "abcabc";
  return std::char_traits<char>::find(s, 6, 'b') == s + 1;
}
static_assert(find_in_string(), "find present");
constexpr bool eof_eq() { return std::char_traits<char>::eq_int_type(std::char_traits<char>::eof(), std::char_traits<char>::eof()); }
static_assert(eof_eq(), "eq_int_type");
int main(){
  std::string s = "constexpr";
  std::printf("len=%zu cmp=%d\n", s.size(), (int)std::char_traits<char>::compare(s.data(), "constexpr2", 9));
  return 0;
}
