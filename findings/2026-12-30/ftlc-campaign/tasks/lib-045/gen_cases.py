STD = 'C++17'
P = '/mnt/sda3/diabloforum/cpp-20250209/en/cpp/'
CASES = [
("path-u8path", "filesystem::u8path", "C++17", "u8path 构造（UTF-8 → path）",
"""// std::filesystem::u8path (C++17) — %(P)sfilesystem/path/u8path.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::path p = fs::u8path("a/b.txt"); fs::path q = fs::u8path(std::string("c\\xc3\\xa9"));
  printf("%s %zu\\n", p.filename().string().c_str(), q.native().size()); return 0; }"""),
("not-fn", "not_fn", "C++17", "std::not_fn 否定谓词",
"""// std::not_fn (C++17) — %(P)sutility/functional/not_fn.html
#include <functional>
#include <cstdio>
int main(){ auto f = std::not_fn([](int x){ return x > 0; });
  printf("%d %d\\n", (int)f(1), (int)f(-1)); return 0; }"""),
("default-searcher", "default_searcher", "C++17", "default_searcher + search",
"""// std::default_searcher (C++17) — %(P)sutility/functional/default_searcher.html
#include <functional>
#include <algorithm>
#include <string>
#include <cstdio>
int main(){ std::string s = "hello world";
  std::string pat = "world";
  auto it = std::search(s.begin(), s.end(), std::default_searcher(pat.begin(), pat.end()));
  printf("%ld\\n", (long)(it - s.begin())); return 0; }"""),
("boyer-moore-searcher", "boyer_moore_searcher", "C++17", "boyer_moore_searcher + search",
"""// std::boyer_moore_searcher (C++17) — %(P)sutility/functional/boyer_moore_searcher.html
#include <functional>
#include <algorithm>
#include <string>
#include <cstdio>
int main(){ std::string s = "hello world";
  std::string pat = "world";
  auto it = std::search(s.begin(), s.end(), std::boyer_moore_searcher(pat.begin(), pat.end()));
  printf("%ld\\n", (long)(it - s.begin())); return 0; }"""),
("boyer-moore-horspool-searcher", "boyer_moore_horspool_searcher", "C++17", "boyer_moore_horspool_searcher + search",
"""// std::boyer_moore_horspool_searcher (C++17) — %(P)sutility/functional/boyer_moore_horspool_searcher.html
#include <functional>
#include <algorithm>
#include <string>
#include <cstdio>
int main(){ std::string s = "hello world";
  std::string pat = "world";
  auto it = std::search(s.begin(), s.end(), std::boyer_moore_horspool_searcher(pat.begin(), pat.end()));
  printf("%ld\\n", (long)(it - s.begin())); return 0; }"""),
("header-functional", "header <functional>", "C++17", "<functional> 头可用：function/bind/plus",
"""// header <functional> (C++17) — %(P)sheader/functional.html
#include <functional>
#include <cstdio>
int main(){ std::plus<int> p; std::function<int(int)> f = std::bind(p, 10, std::placeholders::_1);
  printf("%d\\n", f(5)); return 0; }"""),
("bad-optional-access", "bad_optional_access", "C++17", "bad_optional_access 异常类型",
"""// std::bad_optional_access (C++17) — %(P)sutility/optional/bad_optional_access.html
#include <optional>
#include <cstdio>
int main(){ std::optional<int> o; bool threw = false;
  try { (void)o.value(); } catch (const std::bad_optional_access&) { threw = true; }
  printf("%d\\n", (int)threw); return 0; }"""),
("optional-hash", "hash<optional>", "C++17", "hash<optional<T>> 存在",
"""// std::hash<std::optional> (C++17) — %(P)sutility/optional/hash.html
#include <optional>
#include <functional>
#include <cstdio>
int main(){ std::hash<std::optional<int>> h; std::optional<int> a{5}, b{5};
  printf("%d\\n", (int)(h(a) == h(b))); return 0; }"""),
("nullopt-t", "nullopt_t", "C++17", "nullopt_t / nullopt 常量",
"""// std::nullopt_t (C++17) — %(P)sutility/optional/nullopt_t.html
#include <optional>
#include <cstdio>
int main(){ std::optional<int> o(std::nullopt); printf("%d\\n", (int)o.has_value()); return 0; }"""),
("nullopt", "nullopt", "C++17", "std::nullopt 用于 reset/赋值",
"""// std::nullopt (C++17) — %(P)sutility/optional/nullopt.html
#include <optional>
#include <cstdio>
int main(){ std::optional<int> o{1}; o = std::nullopt; printf("%d\\n", (int)o.has_value()); return 0; }"""),
("optional-cmp", "optional::operator cmp", "C++17", "optional 比较（含与 nullopt 比较）",
"""// std::optional comparison (C++17) — %(P)sutility/optional/operator_cmp.html
#include <optional>
#include <cstdio>
int main(){ std::optional<int> a{1}, b{2}, c;
  printf("%d %d %d %d\\n", (int)(a==a), (int)(a<b), (int)(a==c), (int)(c==std::nullopt)); return 0; }"""),
("optional-swap2", "swap(std::optional)", "C++17", "非成员 swap(optional)",
"""// std::swap(std::optional) (C++17) — %(P)sutility/optional/swap2.html
#include <optional>
#include <cstdio>
int main(){ std::optional<int> a{1}, b{2}; swap(a, b); printf("%d %d\\n", *a, *b); return 0; }"""),
("make-optional", "make_optional", "C++17", "std::make_optional 从多个参数构造",
"""// std::make_optional (C++17) — %(P)sutility/optional/make_optional.html
#include <optional>
#include <string>
#include <cstdio>
int main(){ auto o = std::make_optional<std::string>(2, 'z'); printf("%s\\n", o->c_str()); return 0; }"""),
("basic-regex-deduction", "basic_regex deduction guides", "C++17", "basic_regex CTAD",
"""// deduction guides for std::basic_regex (C++17) — %(P)sregex/basic_regex/deduction_guides.html
#include <regex>
#include <cstdio>
int main(){ std::basic_regex re(std::string("a+")); printf("%d\\n", (int)std::regex_search(std::string("caa"), re)); return 0; }"""),
("regex-mark-count", "basic_regex::mark_count", "C++17", "basic_regex mark_count",
"""// std::basic_regex::mark_count (C++17) — %(P)sregex/basic_regex/mark_count.html
#include <regex>
#include <cstdio>
int main(){ std::regex re("(a)(b(c))"); printf("%zu\\n", re.mark_count()); return 0; }"""),
("regex-match", "regex_match", "C++17", "std::regex_match 全串匹配",
"""// std::regex_match (C++17) — %(P)sregex/regex_match.html
#include <regex>
#include <cstdio>
int main(){ std::string s = "abc123"; std::smatch m; bool b = std::regex_match(s, m, std::regex("([a-z]+)([0-9]+)"));
  printf("%d %zu %d\\n", (int)b, m.size(), (int)(m[2].str() == "123")); return 0; }"""),
("basic-regex-swap2", "swap(std::basic_regex)", "C++17", "非成员 swap(basic_regex)",
"""// std::swap(std::basic_regex) (C++17) — %(P)sregex/basic_regex/swap2.html
#include <regex>
#include <cstdio>
int main(){ std::regex a("a"), b("b"); swap(a, b); printf("%d\\n", (int)std::regex_match(std::string("b"), a)); return 0; }"""),
("numeric", "numerics library", "C++17", "numeric 库页：gcd/lcm/accumulate",
"""// Numerics library (C++17) — %(P)snumeric.html
#include <numeric>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3}; int g = std::gcd(12, 18); int l = std::lcm(4, 6);
  printf("%d %d %d\\n", g, l, std::accumulate(v.begin(), v.end(), 0)); return 0; }"""),
("valarray-deduction", "valarray deduction guides", "C++17", "valarray 构造（CTAD 探测）",
"""// deduction guides for std::valarray (C++17) — %(P)snumeric/valarray/deduction_guides.html
#include <valarray>
#include <cstdio>
int main(){ std::valarray<int> v{1,2,3}; printf("%zu %d\\n", v.size(), (int)v.sum()); return 0; }"""),
("mask-array", "mask_array", "C++17", "valarray 掩码子集赋值",
"""// std::mask_array (C++17) — %(P)snumeric/valarray/mask_array.html
#include <valarray>
#include <cstdio>
int main(){ std::valarray<int> v{1,2,3,4}; std::valarray<bool> m{false,true,false,true};
  v[m] = 9; printf("%d %d %d\\n", v[0], v[1], v[3]); return 0; }"""),
]
