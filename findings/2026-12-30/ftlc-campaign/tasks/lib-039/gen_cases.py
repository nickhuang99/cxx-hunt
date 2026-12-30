STD = 'C++20'
P = '/mnt/sda3/diabloforum/cpp-20250209/en/cpp/'
CASES = [
("utility", "utility", "C++20", "utility 库页：pair/make_pair/exchange/move 组合穿透",
"""// utility library (C++20) — %(P)sutility.html
#include <utility>
#include <cstdio>
int main(){ std::pair<int,const char*> p = std::make_pair(3, "ab"); int x = 1; int y = std::exchange(x, 5);
  std::pair<int,int> q = std::move(p) .first == 3 ? std::make_pair(1,2) : std::make_pair(0,0);
  printf("%%d %%s %%d %%d %%d %%d\\n", p.first+1, p.second, x, y, q.first, q.second); return 0; }"""),
("tuple-cat", "tuple_cat", "C++20", "tuple_cat 拼接 tuple<int>+tuple<char,double>",
"""// std::tuple_cat (C++20) — %(P)sutility/tuple/tuple_cat.html
#include <tuple>
#include <cstdio>
int main(){ auto t = std::tuple_cat(std::make_tuple(1), std::make_tuple('a', 2.5), std::make_tuple(true));
  printf("%%d %%c %%.1f %%d %%zu\\n", std::get<0>(t), std::get<1>(t), std::get<2>(t), (int)std::get<3>(t), std::tuple_size_v<decltype(t)>); return 0; }"""),
("swap", "swap", "C++20", "std::swap 基础类型/容器/数组",
"""// std::swap (C++20) — %(P)salgorithm/swap.html
#include <utility>
#include <vector>
#include <cstdio>
int main(){ int a=1,b=2; std::swap(a,b); std::vector<int> v{1,2,3}, w{9};
  std::swap(v,w); int arr[2]={4,5}, arr2[2]={6,7}; std::swap(arr,arr2);
  printf("%%d %%d %%zu %%d %%d %%d\\n", a, b, v.size(), w[0], arr[0], arr2[1]); return 0; }"""),
("memory", "memory", "C++20", "memory 库页：unique_ptr/shared_ptr/make_unique 基础",
"""// memory library (C++20) — %(P)smemory.html
#include <memory>
#include <cstdio>
int main(){ auto u = std::make_unique<int>(7); auto s = std::make_shared<int>(3); std::shared_ptr<int> s2 = s;
  printf("%%d %%d %%ld\\n", *u, *s2, (long)s.use_count()); return 0; }"""),
("path-cmp", "path::operator cmp", "C++20", "filesystem::path 比较运算符 ==/!=/<",
"""// filesystem::path comparison (C++20) — %(P)sfilesystem/path/operator_cmp.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::path a("a/b"), b("a/b"), c("a/c");
  printf("%%d %%d %%d %%d\\n", (int)(a==b), (int)(a!=c), (int)(a<c), (int)(c<=a)); return 0; }"""),
("file-status-eq", "file_status::operator==", "C++20", "file_status 相等比较",
"""// file_status::operator== (C++20) — %(P)sfilesystem/file_status/operator==.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::file_status s1(fs::file_type::regular, fs::perms::owner_read), s2(fs::file_type::regular, fs::perms::owner_read), s3(fs::file_type::directory);
  printf("%%d %%d\\n", (int)(s1==s2), (int)(s1==s3)); return 0; }"""),
("dir-entry-cmp-a", "directory_entry::operator cmp (==)", "C++20", "directory_entry 相等比较（由 path 构造）",
"""// directory_entry comparison (C++20) — %(P)sfilesystem/directory_entry/operator_cmp.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::directory_entry a(fs::path("x/y")), b(fs::path("x/y")), c(fs::path("x/z"));
  printf("%%d %%d\\n", (int)(a==b), (int)(a==c)); return 0; }"""),
("dir-entry-cmp-b", "directory_entry::operator cmp (<)", "C++20", "directory_entry 序比较 < / <=",
"""// directory_entry ordering (C++20) — %(P)sfilesystem/directory_entry/operator_cmp.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::directory_entry a(fs::path("a")), b(fs::path("b"));
  printf("%%d %%d %%d\\n", (int)(a<b), (int)(b<a), (int)(a<=b)); return 0; }"""),
("file-status-permissions", "file_status::permissions", "C++20", "file_status::permissions getter/setter",
"""// file_status::permissions (C++20) — %(P)sfilesystem/file_status/permissions.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::file_status s(fs::file_type::regular, fs::perms::owner_read);
  s.permissions(fs::perms::owner_read | fs::perms::owner_write);
  printf("%%d %%d\\n", (int)((s.permissions() & fs::perms::owner_write) != fs::perms::none), (int)((s.permissions() & fs::perms::group_read) != fs::perms::none)); return 0; }"""),
("dir-entry-status", "directory_entry::status", "C++20", "directory_entry::status 对不存在路径 → not_found",
"""// directory_entry::status (C++20) — %(P)sfilesystem/directory_entry/status.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ std::error_code ec; fs::directory_entry e(fs::path("/no/such/path/ftlc"));
  fs::file_status st = e.status(ec);
  printf("%%d %%d\\n", (int)(st.type() == fs::file_type::not_found), (int)(bool)ec); return 0; }"""),
("take-view-sentinel", "take_view::sentinel", "C++20", "take_view sentinel 与迭代器比较",
"""// take_view::sentinel (C++20) — %(P)sranges/take_view/sentinel.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5}; auto tv = std::views::take(v, 3);
  auto it = tv.begin(); auto se = tv.end(); int n=0, s=0; while (it != se) { s += *it; ++it; ++n; }
  printf("%%d %%d\\n", n, s); return 0; }"""),
("standard-library", "standard library", "C++20", "标准库页：<version> 与 std::size/std::ssize",
"""// C++ standard library (C++20) — %(P)sstandard_library.html
#include <version>
#include <iterator>
#include <cstdio>
int main(){ int a[4]={1,2,3,4}; printf("%%zu %%ld %%ld\\n", std::size(a), (long)std::ssize(a), (long)sizeof(int)); return 0; }"""),
("elements-view-iter-cmp", "elements_view::iterator operator cmp", "C++20", "elements_view 迭代器比较 ==/< ",
"""// elements_view::iterator comparison (C++20) — %(P)sranges/elements_view/iterator/operator_cmp.html
#include <ranges>
#include <tuple>
#include <cstdio>
int main(){ std::tuple<int,char> a[4] = {{1,'a'},{2,'b'},{3,'c'},{4,'d'}};
  auto ev = std::views::elements<0>(a); auto b = ev.begin(), e = ev.end();
  printf("%%d %%d %%d\\n", (int)(b==ev.begin()), (int)(b!=e), (int)(b<e)); return 0; }"""),
("elements-view-iter-arith", "elements_view::iterator operator arith", "C++20", "elements_view 迭代器 + - 与 +=",
"""// elements_view::iterator arithmetic (C++20) — %(P)sranges/elements_view/iterator/operator_arith2.html
#include <ranges>
#include <tuple>
#include <cstdio>
int main(){ std::tuple<int,char> a[4] = {{1,'a'},{2,'b'},{3,'c'},{4,'d'}};
  auto ev = std::views::elements<0>(a); auto it = ev.begin();
  it += 2; int v = *it; auto it2 = it - 1; auto d = it + 1 - it;
  printf("%%d %%d %%d\\n", v, *it2, (int)d); return 0; }"""),
("transform-view-iter", "transform_view::iterator", "C++20", "transform_view 迭代器 解引用/++/[]",
"""// transform_view::iterator (C++20) — %(P)sranges/transform_view/iterator.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4}; auto tv = v | std::views::transform([](int x){ return x*x; });
  auto it = tv.begin(); int a=*it; ++it; int b=*it; int c = it[1]; printf("%%d %%d %%d\\n", a, b, c); return 0; }"""),
("elements-view-sentinel-cmp", "elements_view::sentinel operator cmp", "C++20", "elements_view sentinel 与迭代器 ==",
"""// elements_view::sentinel comparison (C++20) — %(P)sranges/elements_view/sentinel/operator_cmp.html
#include <ranges>
#include <tuple>
#include <cstdio>
int main(){ std::tuple<int,char> a[3] = {{1,'a'},{2,'b'},{3,'c'}};
  auto ev = std::views::elements<0>(a); auto it = ev.begin(); auto se = ev.end();
  int n=0; while (!(it == se)) { ++it; ++n; } printf("%%d %%d\\n", n, (int)(it == se)); return 0; }"""),
("elements-view-sentinel-diff", "elements_view::sentinel operator-", "C++20", "sentinel - iterator 得距离",
"""// elements_view::sentinel operator- (C++20) — %(P)sranges/elements_view/sentinel/operator-.html
#include <ranges>
#include <tuple>
#include <cstdio>
int main(){ std::tuple<int,char> a[5] = {{1,'a'},{2,'b'},{3,'c'},{4,'d'},{5,'e'}};
  auto ev = std::views::elements<0>(a); auto it = ev.begin();
  printf("%%ld %%ld\\n", (long)(ev.end() - it), (long)(ev.end() - (it + 2))); return 0; }"""),
("elements-view-iter-deref", "elements_view::iterator operator*", "C++20", "elements_view 解引用/->/operator[]",
"""// elements_view::iterator operator* (C++20) — %(P)sranges/elements_view/iterator/operator*.html (本地镜像缺页，按页面主题)
#include <ranges>
#include <tuple>
#include <cstdio>
int main(){ std::tuple<int,char> a[3] = {{7,'a'},{8,'b'},{9,'c'}};
  auto ev = std::views::elements<0>(a); auto it = ev.begin();
  int x = *it; int y = *(it + 1); printf("%%d %%d\\n", x, y); return 0; }"""),
("elements-view-iter-index", "elements_view::iterator operator[]", "C++20", "elements_view iterator operator[] (at)",
"""// elements_view::iterator operator[] (C++20) — %(P)sranges/elements_view/iterator/operator_at.html
#include <ranges>
#include <tuple>
#include <cstdio>
int main(){ std::tuple<int,char> a[3] = {{7,'a'},{8,'b'},{9,'c'}};
  auto ev = std::views::elements<0>(a); auto it = ev.begin();
  printf("%%d %%d\\n", it[0], it[2]); return 0; }"""),
("join-view-iter-cmp", "join_view::iterator operator cmp", "C++20", "join_view 迭代器之间 ==",
"""// join_view::iterator operator== (C++20) — %(P)sranges/join_view/iterator/operator_cmp.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<std::vector<int>> vv{{1,2},{3},{4,5}};
  auto jv = vv | std::views::join; auto a = jv.begin(), b = jv.begin(), e = jv.end();
  ++b; printf("%%d %%d %%d\\n", (int)(a==b), (int)(a==e), (int)(a==jv.begin())); return 0; }"""),
]
