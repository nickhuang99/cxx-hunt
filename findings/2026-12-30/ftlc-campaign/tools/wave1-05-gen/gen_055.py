from common import emit
B = "lib-055"
C = []
C.append(r'''#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> a{1, 2, 3, 4}, t, f;
  std::partition_copy(a.begin(), a.end(), std::back_inserter(t), std::back_inserter(f),
                      [](int x){ return x % 2 == 1; });
  std::cout << t.size() << f.size() << " " << t[0] << t[1] << f[0] << f[1] << "\n";
  return (t.size() == 2 && f.size() == 2 && t[0] == 1 && f[0] == 2) ? 0 : 1;
}
''')
C.append(r'''#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2, 3, 4, 5};
  auto p = std::partition(v.begin(), v.end(), [](int x){ return x < 4; });
  bool ok = std::is_partitioned(v.begin(), v.end(), [](int x){ return x < 4; });
  std::cout << ok << " " << (p - v.begin()) << "\n";
  return (ok && (p - v.begin()) == 3) ? 0 : 1;
}
''')
C.append(r'''#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2, 3, 4, 5};
  auto it = std::partition_point(v.begin(), v.end(), [](int x){ return x < 4; });
  std::cout << (*it) << " " << (it - v.begin()) << "\n";
  return (*it == 4) ? 0 : 1;
}
''')
C.append(r'''#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> a{1, 2, 3}, b{1, 3};
  bool s = std::is_sorted(a.begin(), a.end());
  bool ns = std::is_sorted(b.begin(), b.end());
  std::cout << s << ns << "\n";
  return (s && !ns) ? 0 : 1;
}
''')
C.append(r'''#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 3, 5, 4};
  auto it = std::is_sorted_until(v.begin(), v.end());
  std::cout << (it - v.begin()) << " " << *it << "\n";
  return ((it - v.begin()) == 3) ? 0 : 1;
}
''')
C.append(r'''#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> h{9, 5, 7, 1};
  bool a = std::is_heap(h.begin(), h.end(), std::greater<int>());
  bool b = std::is_heap(h.begin(), h.end());
  std::cout << a << b << "\n";
  return (a && !b) ? 0 : 1;
}
''')
C.append(r'''#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> h{9, 5, 7, 10};
  auto it = std::is_heap_until(h.begin(), h.end());
  std::cout << (it - h.begin()) << " " << *it << "\n";
  return (*it == 10) ? 0 : 1;
}
''')
C.append(r'''#include <algorithm>
#include <utility>
#include <iostream>
int main() {
  auto p = std::minmax(3, 1);
  auto q = std::minmax({4, 2, 8, 1});
  std::cout << p.first << p.second << " " << q.first << q.second << "\n";
  return (p.first == 1 && p.second == 3 && q.first == 1 && q.second == 8) ? 0 : 1;
}
''')
C.append(r'''#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{3, 1, 4, 1, 5};
  auto p = std::minmax_element(v.begin(), v.end());
  std::cout << *p.first << " " << *p.second << "\n";
  return (*p.first == 1 && *p.second == 5) ? 0 : 1;
}
''')
C.append(r'''#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> a{1, 2, 3}, b{3, 1, 2}, c{1, 2, 4};
  bool ab = std::is_permutation(a.begin(), a.end(), b.begin());
  bool ac = std::is_permutation(a.begin(), a.end(), c.begin());
  std::cout << ab << ac << "\n";
  return (ab && !ac) ? 0 : 1;
}
''')
C.append(r'''#include <locale>
#include <iostream>
int main() {
  const std::ctype<char>& ct = std::use_facet<std::ctype<char>>(std::locale::classic());
  bool b = ct.is(std::ctype_base::blank, ' ');
  bool nb = ct.is(std::ctype_base::blank, '\n');
  std::cout << b << nb << "\n";
  return (b && !nb) ? 0 : 1;
}
''')
C.append(r'''#include <locale>
#include <iostream>
int main() {
  std::locale loc = std::locale::classic();
  bool b = std::isblank(' ', loc);
  bool nb = std::isblank('\t', loc);
  std::cout << b << nb << "\n";
  return (b && nb) ? 0 : 1;
}
''')
C.append(r'''#include <locale>
#include <iostream>
int main() {
  std::wstring_convert<std::codecvt_utf8<char32_t>, char32_t> conv;
  std::string s = conv.to_bytes(U"hi");
  std::u32string w = conv.from_bytes(s);
  std::cout << s << " " << (w == U"hi") << "\n";
  return (w == U"hi") ? 0 : 1;
}
''')
C.append(r'''#include <locale>
#include <iostream>
int main() {
  std::wbuffer_convert<std::codecvt_utf8<wchar_t>> conv(std::cout.rdbuf());
  std::wostream os(&conv);
  os << L"hi" << flush;
  std::cout << "\n";
  return 0;
}
''')
C.append(r'''#include <locale>
#include <iostream>
int main() {
  std::locale loc = std::locale::classic();
  bool ok = std::has_facet<std::codecvt_utf8<wchar_t>>(std::locale::classic());
  std::wstring_convert<std::codecvt_utf8<wchar_t>> c;
  std::string s = c.to_bytes(L"abc");
  (void)loc;
  std::cout << s << " " << ok << "\n";
  return s == "abc" ? 0 : 1;
}
''')
C.append(r'''#include <locale>
#include <iostream>
int main() {
  std::wstring_convert<std::codecvt_utf16<wchar_t>, wchar_t> conv;
  std::string s = conv.to_bytes(L"x");
  std::cout << s.size() << "\n";
  return s.size() == 2 ? 0 : 1;
}
''')
C.append(r'''#include <locale>
#include <iostream>
int main() {
  std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t> conv;
  std::u16string u = conv.from_bytes("ok");
  std::cout << u.size() << " " << ((char)('a'+(u[0]-'a'))) << "\n";
  return (u.size() == 2 && u[0] == u'o' && u[1] == u'k') ? 0 : 1;
}
''')
C.append(r'''#include <locale>
#include <iostream>
int main() {
  std::codecvt_mode m = std::codecvt_mode::little_endian;
  std::wstring_convert<std::codecvt_utf16<wchar_t, 0x10ffff, (std::codecvt_mode)3>, wchar_t> conv;
  std::string s = conv.to_bytes(L"z");
  std::cout << (m == std::codecvt_mode::little_endian) << " " << s.size() << "\n";
  return s.size() == 2 ? 0 : 1;
}
''')
C.append(r'''#include <cstdint>
#include <iostream>
int main() {
  int8_t a = -1; uint64_t b = UINT64_MAX; intptr_t c = -2;
  std::cout << (int)a << " " << (b == ~0ull) << " " << (int)c << "\n";
  return ((int)a == -1 && b == ~0ull && (int)c == -2) ? 0 : 1;
}
''')
C.append(r'''#include <initializer_list>
#include <vector>
#include <iostream>
int main() {
  std::initializer_list<int> il = {1, 2, 3};
  int s = 0; for (int x : il) s += x;
  std::vector<int> v(il);
  std::cout << s << " " << v.size() << "\n";
  return (s == 6 && v.size() == 3) ? 0 : 1;
}
''')
emit(B, C)
