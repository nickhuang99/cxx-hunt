from common import emit
B = "lib-061"
C = []
C.append(r'''#include <system_error>
#include <iostream>
int main() {
  std::error_code ec(5, std::generic_category());
  std::cout << ec.value() << " " << (bool)ec << " " << ec.message().size() << "\n";
  ec.clear();
  std::cout << ec.value() << " " << (bool)ec << "\n";
  return ec.value() == 0 ? 0 : 1;
}
''')
C.append(r'''#include <system_error>
#include <iostream>
int main() {
  std::error_code ec = std::make_error_code(std::errc::no_such_file_or_directory);
  std::system_error se(ec, "ctx");
  bool ok = se.code() == ec && se.what() != nullptr;
  std::cout << ok << " " << se.code().value() << "\n";
  return ok ? 0 : 1;
}
''')
C.append(r'''#include <locale>
#include <iostream>
int main() {
  std::locale loc("C");
  std::cout << loc.name() << " " << (loc == std::locale::classic()) << "\n";
  return loc.name() == "C" ? 0 : 1;
}
''')
C.append(r'''#include <regex>
#include <string>
#include <iostream>
int main() {
  std::basic_regex<char> re("[a-z]+");
  std::cout << (re.mark_count() == 0) << " " << re.flags() << "\n";
  return re.mark_count() == 0 ? 0 : 1;
}
''')
C.append(r'''#include <regex>
#include <string>
#include <iostream>
int main() {
  std::string s = "abc123";
  std::smatch m;
  std::regex_search(s, m, std::regex("([a-z]+)([0-9]+)"));
  std::cout << m.size() << " " << m.str(1) << " " << m.str(2) << " " << m[1].matched << "\n";
  return (m.size() == 3 && m.str(1) == "abc" && m.str(2) == "123") ? 0 : 1;
}
''')
C.append(r'''#include <regex>
#include <string>
#include <iostream>
int main() {
  std::string s = "a1b2c3";
  std::regex re("[0-9]");
  std::sregex_token_iterator it(s.begin(), s.end(), re, -1), end;
  int n = 0; std::string joined;
  for (; it != end; ++it) { n++; joined += it->str(); }
  std::cout << n << " " << joined << "\n";
  return (n == 4 && joined == "abc") ? 0 : 1;
}
''')
C.append(r'''#include <regex>
#include <string>
#include <iostream>
int main() {
  std::string s = "foo bar";
  bool a = std::regex_match(s, std::regex("foo bar"));
  bool b = std::regex_match(s, std::regex("foo"));
  std::cout << a << b << "\n";
  return (a && !b) ? 0 : 1;
}
''')
C.append(r'''#include <regex>
#include <string>
#include <iostream>
int main() {
  std::string s = "xxx2024yyy";
  std::smatch m;
  bool a = std::regex_search(s, m, std::regex("[0-9]+"));
  bool b = std::regex_search(s, std::regex("zzz"));
  std::cout << a << b << " " << m.str() << "\n";
  return (a && !b && m.str() == "2024") ? 0 : 1;
}
''')
C.append(r'''#include <regex>
#include <string>
#include <iostream>
int main() {
  std::string s = "cat dog";
  std::string r = std::regex_replace(s, std::regex("([a-z]+)"), "[$1]");
  std::cout << r << "\n";
  return r == "[cat] [dog]" ? 0 : 1;
}
''')
C.append(r'''#include <regex>
#include <string>
#include <iostream>
int main() {
  std::string s = "a1b2";
  std::regex re("[0-9]");
  std::sregex_iterator it(s.begin(), s.end(), re), end;
  int n = 0;
  for (; it != end; ++it) n++;
  std::cout << n << "\n";
  return n == 2 ? 0 : 1;
}
''')
C.append(r'''#include <regex>
#include <string>
#include <iostream>
int main() {
  std::string s = "x=1,y=2";
  std::regex re("([a-z])=([0-9])");
  std::sregex_token_iterator it(s.begin(), s.end(), re, 1), end;
  std::string out;
  for (; it != end; ++it) out += it->str();
  std::cout << out << "\n";
  return out == "xy" ? 0 : 1;
}
''')
C.append(r'''#include <regex>
#include <iostream>
int main() {
  try { std::regex re("(unbalanced"); std::cout << "ok?\n"; return 1; }
  catch (const std::regex_error& e) { std::cout << e.code() << " " << (e.what() != nullptr) << "\n"; return 0; }
}
''')
C.append(r'''#include <regex>
#include <string>
#include <iostream>
int main() {
  std::regex re("a+");
  std::regex_traits<char> tr;
  bool ic = tr.isctype('A', std::regex_traits<char>::char_class_type(0));
  (void)ic;
  std::locale l = tr.getloc();
  (void)l;
  std::cout << tr.length("abc") << " " << tr.value('7', 10) << "\n";
  return (tr.length("abc") == 3 && tr.value('7', 10) == 7) ? 0 : 1;
}
''')
C.append(r'''#include <regex>
#include <iostream>
int main() {
  std::regex re("a+", std::regex::icase);
  std::regex_constants::syntax_option_type opt = std::regex_constants::ECMAScript;
  bool m = std::regex_match(std::string("AAA"), re);
  std::cout << m << " " << (opt == std::regex_constants::ECMAScript) << "\n";
  return (m && opt == std::regex_constants::ECMAScript) ? 0 : 1;
}
''')
C.append(r'''#include <regex>
#include <iostream>
int main() {
  std::regex re("a", std::regex::multiline);
  std::regex_constants::match_flag_type f = std::regex_constants::match_default;
  bool m = std::regex_match(std::string("a"), re, f);
  std::cout << m << " " << (std::regex_constants::match_not_bol != f) << "\n";
  return m ? 0 : 1;
}
''')
C.append(r'''#include <regex>
#include <iostream>
int main() {
  std::regex_error e(std::regex_constants::error_badrepeat);
  std::cout << e.code() << " " << (e.code() == std::regex_constants::error_badrepeat) << "\n";
  return e.code() == std::regex_constants::error_badrepeat ? 0 : 1;
}
''')
C.append(r'''#include <regex>
#include <iostream>
int main() {
  std::regex re = std::regex("(\\d+)-(\\d+)", std::regex_constants::ECMAScript);
  std::smatch m;
  std::string s = "12-34";
  std::regex_match(s, m, re);
  std::cout << m[1] << " " << m[2] << "\n";
  return (m[1] == "12" && m[2] == "34") ? 0 : 1;
}
''')
C.append(r'''#include <tuple>
#include <string>
#include <iostream>
int main() {
  using T = std::tuple<int, std::string>;
  std::tuple_element<0, T>::type a = 1;
  std::tuple_element<1, T>::type b = "x";
  static_assert(std::is_same<std::tuple_element<0, T>::type, int>::value, "e0");
  std::cout << a << b << "\n";
  return 0;
}
''')
C.append(r'''#include <utility>
#include <iostream>
#include <vector>
#include <algorithm>
// named requirement: Swappable / ValueSwappable
int main() {
  int a = 1, b = 2;
  using std::swap; swap(a, b);
  std::cout << (a == 2 && b == 1) << "\n";
  return (a == 2 && b == 1) ? 0 : 1;
}
''')
C.append(r'''#include <utility>
#include <iostream>
// named requirement: CopyAssignable / DefaultConstructible via std::swap fallback
struct S { int v; S() : v(0) {} S(int x) : v(x) {} S& operator=(const S&) = default; };
int main() {
  S a(1), b(2);
  std::swap(a, b);
  std::cout << a.v << b.v << "\n";
  return (a.v == 2 && b.v == 1) ? 0 : 1;
}
''')
emit(B, C)
