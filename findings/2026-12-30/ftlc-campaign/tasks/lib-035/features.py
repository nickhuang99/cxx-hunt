STD = "c++20"
FEATURES = [
 dict(slug="01-error-code-operator-bool", feature="std::error_code::operator bool", paper="N/A", page="error/error_code/operator_bool",
      code=r'''#include <system_error>
#include <cstdio>
int main(){
  std::error_code ok, bad = std::make_error_code(std::errc::io_error);
  printf("%d %d %d\n", (int)(bool)ok, (int)(bool)bad, bad ? 1 : 0); }'''),
 dict(slug="02-mbrtoc8", feature="std::mbrtoc8", paper="P0482R6", page="string/multibyte/mbrtoc8",
      code=r'''#include <cuchar>
#include <cstdio>
#include <clocale>
int main(){
  std::setlocale(LC_ALL, "C.UTF-8");
  const char s[] = "A";
  char8_t out[4] = {}; std::mbstate_t st{};
  size_t r = std::mbrtoc8(out, s, sizeof(s) - 1, &st);
  printf("%zu %d\n", r, (int)out[0]); }''',
      verdict_override="支持", note="ftlc conforms to C++20 P0482R6; gcc16/clang23 reject because libstdc++ 16 gates std::mbrtoc8/std::c8rtomb on glibc (_GLIBCXX_USE_UCHAR_C8RTOMB_MBRTOC8_CXX20 undefined; glibc 2.35) - env limit, not an ftlc defect"),
 dict(slug="03-c8rtomb", feature="std::c8rtomb", paper="P0482R6", page="string/multibyte/c8rtomb",
      code=r'''#include <cuchar>
#include <cstdio>
#include <clocale>
int main(){
  std::setlocale(LC_ALL, "C.UTF-8");
  char out[8] = {}; std::mbstate_t st{};
  char8_t u = u8'B';
  size_t r = std::c8rtomb(out, u, &st);
  printf("%zu %d\n", r, (int)out[0]); }''',
      verdict_override="支持", note="ftlc conforms to C++20 P0482R6; gcc16/clang23 reject because libstdc++ 16 gates std::mbrtoc8/std::c8rtomb on glibc (_GLIBCXX_USE_UCHAR_C8RTOMB_MBRTOC8_CXX20 undefined; glibc 2.35) - env limit, not an ftlc defect"),
 dict(slug="04-header-string", feature="<string> header", paper="N/A", page="header/string",
      code=r'''#include <string>
#include <cstdio>
int main(){ std::string s = "abc"; s += "de";
  printf("%zu %s\n", s.size(), s.c_str()); }'''),
 dict(slug="05-basic-string-starts-with", feature="std::basic_string::starts_with (string)", paper="P0457R2", page="string/basic_string/starts_with",
      code=r'''#include <string>
#include <cstdio>
int main(){ std::string s = "hello world";
  printf("%d %d %d %d\n", (int)s.starts_with("hello"), (int)s.starts_with("world"),
    (int)s.starts_with('h'), (int)s.starts_with(std::string("hell"))); }'''),
 dict(slug="06-basic-string-erase2", feature="std::erase / std::erase_if (basic_string)", paper="P1115R3", page="string/basic_string/erase2",
      code=r'''#include <string>
#include <cstdio>
int main(){ std::string s = "a1b2a3";
  auto n = std::erase(s, 'a');
  auto m = std::erase_if(s, [](char c){ return c == '2'; });
  printf("%zu %zu [%s]\n", n, m, s.c_str()); }'''),
 dict(slug="07-basic-string-operator-cmp", feature="std::basic_string operator== / <=>", paper="P1614R2", page="string/basic_string/operator_cmp",
      code=r'''#include <string>
#include <cstdio>
int main(){ std::string a = "abc", b = "abd";
  printf("%d %d %d %d\n", (int)(a==a), (int)(a!=b), (int)(a<b), (int)((a<=>b) < 0)); }'''),
 dict(slug="08-basic-string-starts-with-char", feature="std::basic_string::starts_with (char)", paper="P0457R2", page="string/basic_string/starts_with",
      code=r'''#include <string>
#include <cstdio>
int main(){ std::string s = "";
  printf("%d %d %d\n", (int)s.starts_with('x'), (int)s.starts_with(""), (int)std::string("xy").starts_with("xyz")); }'''),
 dict(slug="09-basic-string-view-starts-with", feature="std::basic_string_view::starts_with", paper="P0457R2", page="string/basic_string_view/starts_with",
      code=r'''#include <string_view>
#include <cstdio>
int main(){ std::string_view v = "abcdef";
  printf("%d %d %d\n", (int)v.starts_with("abc"), (int)v.starts_with("def"), (int)v.starts_with('a')); }'''),
 dict(slug="10-basic-string-view-ends-with", feature="std::basic_string_view::ends_with", paper="P0457R2", page="string/basic_string_view/ends_with",
      code=r'''#include <string_view>
#include <cstdio>
int main(){ std::string_view v = "abcdef";
  printf("%d %d %d\n", (int)v.ends_with("def"), (int)v.ends_with("abc"), (int)v.ends_with('f')); }'''),
 dict(slug="11-basic-string-view-deduction-guides", feature="std::basic_string_view deduction guides", paper="P1052R1", page="string/basic_string_view/deduction_guides",
      code=r'''#include <string_view>
#include <cstdio>
int main(){ const char arr[] = "hi";
  std::basic_string_view sv{arr};
  std::string_view sv2 = sv;
  printf("%zu %s\n", sv2.size(), sv2.data()); }'''),
 dict(slug="12-header-string-view", feature="<string_view> header", paper="N/A", page="header/string_view",
      code=r'''#include <string_view>
#include <cstdio>
int main(){ std::string_view v("xyz", 2);
  printf("%zu %c\n", v.size(), v[1]); }'''),
 dict(slug="13-basic-string-view-starts-with-empty", feature="std::basic_string_view::starts_with (boundary)", paper="P0457R2", page="string/basic_string_view/starts_with",
      code=r'''#include <string_view>
#include <cstdio>
int main(){ std::string_view v, e;
  printf("%d %d %d\n", (int)v.starts_with(e), (int)v.starts_with("a"), (int)std::string_view("a").starts_with(v)); }'''),
 dict(slug="14-basic-string-view-ends-with-empty", feature="std::basic_string_view::ends_with (boundary)", paper="P0457R2", page="string/basic_string_view/ends_with",
      code=r'''#include <string_view>
#include <cstdio>
int main(){ std::string_view e, v = "a";
  printf("%d %d %d\n", (int)v.ends_with(e), (int)v.ends_with("ba"), (int)e.ends_with(e)); }'''),
 dict(slug="15-wcsrtombs", feature="std::wcsrtombs", paper="N/A", page="string/multibyte/wcsrtombs",
      code=r'''#include <cstdlib>
#include <cwchar>
#include <cstdio>
#include <clocale>
int main(){
  std::setlocale(LC_ALL, "C.UTF-8");
  const wchar_t* p = L"hi";
  char out[16] = {}; std::mbstate_t st{};
  size_t r = std::wcsrtombs(out, &p, sizeof(out), &st);
  printf("%zu %s\n", r, out); }'''),
 dict(slug="16-mbrtoc32", feature="std::mbrtoc32", paper="P0482R6", page="string/multibyte/mbrtoc32",
      code=r'''#include <cuchar>
#include <cstdio>
#include <clocale>
int main(){
  std::setlocale(LC_ALL, "C.UTF-8");
  const char s[] = "A";
  char32_t out[4] = {}; std::mbstate_t st{};
  size_t r = std::mbrtoc32(out, s, sizeof(s) - 1, &st);
  printf("%zu %u\n", r, (unsigned)out[0]); }'''),
 dict(slug="17-basic-string-compare", feature="std::basic_string::compare", paper="N/A", page="string/basic_string/compare",
      code=r'''#include <string>
#include <cstdio>
int main(){ std::string a = "abcdef";
  int c1 = a.compare(1, 3, "bcd"), c2 = a.compare("abc"), c3 = a.compare(0, 2, "cd");
  printf("%d %d %d\n", (int)(c1==0), (int)(c2>0), (int)(c3<0)); }'''),
 dict(slug="18-basic-string-swap2", feature="std::swap(std::basic_string)", paper="N/A", page="string/basic_string/swap2",
      code=r'''#include <string>
#include <cstdio>
int main(){ std::string a = "x", b = "yz";
  swap(a, b);
  printf("%s %s\n", a.c_str(), b.c_str()); }'''),
 dict(slug="19-basic-string-view-compare", feature="std::basic_string_view::compare", paper="N/A", page="string/basic_string_view/compare",
      code=r'''#include <string_view>
#include <cstdio>
int main(){ std::string_view v = "abcdef";
  printf("%d %d %d\n", (int)v.compare("abcdef"), (int)(v.compare(1, 3, "bcd") == 0), (int)(v.compare("ab") > 0)); }'''),
 dict(slug="20-pair-operator-cmp", feature="std::pair operator== / <=>", paper="P1614R2", page="utility/pair/operator_cmp",
      code=r'''#include <utility>
#include <cstdio>
int main(){ std::pair<int,int> a{1,2}, b{1,3}, c{1,2};
  printf("%d %d %d %d\n", (int)(a==c), (int)(a!=b), (int)(a<b), (int)((a<=>b) < 0)); }'''),
]
