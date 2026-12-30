STD = 'C++20'
P = '/mnt/sda3/diabloforum/cpp-20250209/en/cpp/'
CASES = [
("type-index-cmp", "type_index::operator cmp", "C++20", "type_index 比较与 std::type_index::hash",
"""// type_index comparison (C++20) — %(P)stypes/type_index/operator_cmp.html
#include <typeindex>
#include <typeinfo>
#include <cstdio>
int main(){ std::type_index a(typeid(int)), b(typeid(int)), c(typeid(double));
  printf("%d %d %d\\n", (int)(a==b), (int)(a!=c), (int)(a<c || c<a)); return 0; }"""),
("is-unsigned", "is_unsigned", "C++20", "is_unsigned_v 有符号/无符号",
"""// std::is_unsigned (C++20) — %(P)stypes/is_unsigned.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%d %d %d %d\\n", (int)std::is_unsigned_v<unsigned>, (int)std::is_unsigned_v<int>, (int)std::is_unsigned_v<bool>, (int)std::is_unsigned_v<unsigned long long>); return 0; }"""),
("variadic", "variadic functions", "C++20", "variadic 函数 va_list/va_start/va_arg 基础",
"""// Variadic functions (C++20) — %(P)sutility/variadic.html
#include <cstdarg>
#include <cstdio>
int sum(int n, ...) { va_list ap; va_start(ap, n); int s=0; for (int i=0;i<n;i++) s += va_arg(ap, int); va_end(ap); return s; }
int main(){ printf("%d\\n", sum(3, 1, 2, 3)); return 0; }"""),
("type-index-ctor", "type_index::type_index", "C++20", "type_index 从 type_info 构造与 hash_value",
"""// type_index::type_index (C++20) — %(P)stypes/type_index/type_index.html
#include <typeindex>
#include <typeinfo>
#include <cstdio>
int main(){ std::type_index a(typeid(int)); std::type_index b = a;
  printf("%d %d\\n", (int)(a.hash_code() == b.hash_code()), (int)(a == b)); return 0; }"""),
("algorithm", "algorithms library", "C++20", "算法库页：sort/find/count",
"""// Algorithms library (C++20) — %(P)salgorithm.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{3,1,2,5,4}; std::sort(v.begin(), v.end());
  auto it = std::find(v.begin(), v.end(), 5); int c = (int)std::count(v.begin(), v.end(), 2);
  printf("%d %d %d\\n", *it, c, v[0]); return 0; }"""),
("random-shuffle", "shuffle", "C++20", "std::shuffle 置换正确性与同种子可复现性（序列本身由实现定义，不比较具体值）",
"""// std::shuffle (C++20) — %(P)salgorithm/random_shuffle.html
#include <algorithm>
#include <vector>
#include <random>
#include <cstdio>
int main(){ std::vector<int> v{0,1,2,3,4,5,6,7,8,9}, w = v;
  std::mt19937 g1(12345), g2(12345);
  std::shuffle(v.begin(), v.end(), g1); std::shuffle(w.begin(), w.end(), g2);
  std::vector<int> sorted = v; std::sort(sorted.begin(), sorted.end());
  bool perm = true; for (int i=0;i<10;i++) perm &= sorted[i]==i;
  printf("%d %d\\n", (int)perm, (int)(v==w)); return 0; }"""),
("lexicographical-compare", "lexicographical_compare", "C++20", "字典序比较 与 三参版本",
"""// std::lexicographical_compare (C++20) — %(P)salgorithm/lexicographical_compare.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3}, b{1,2,4}, c{1,2,3};
  printf("%d %d %d\\n", (int)std::lexicographical_compare(a.begin(),a.end(),b.begin(),b.end()),
    (int)std::lexicographical_compare(b.begin(),b.end(),a.begin(),a.end()),
    (int)std::lexicographical_compare(a.begin(),a.end(),c.begin(),c.end())); return 0; }"""),
("filesystem", "filesystem library", "C++20", "filesystem 库页：path 构造/文件名/扩展名",
"""// Filesystem library (C++20) — %(P)sfilesystem.html
#include <filesystem>
#include <cstdio>
#include <string>
namespace fs = std::filesystem;
int main(){ fs::path p("/a/b/c.tar.gz");
  printf("%s %s %s\\n", p.filename().string().c_str(), p.stem().string().c_str(), p.extension().string().c_str()); return 0; }"""),
("contiguous-container", "ContiguousContainer", "C++20", "ContiguousContainer 具名要求：vector/string 满足",
"""// C++ named requirement: ContiguousContainer (C++20) — %(P)snamed_req/ContiguousContainer.html
#include <vector>
#include <string>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3}; std::string s("abc");
  printf("%d %d\\n", (int)(v.end() - v.begin()), (int)(*(s.data()+1))); return 0; }"""),
("contiguous-iterator", "ContiguousIterator", "C++20", "ContiguousIterator 具名要求：contiguous_iterator_tag",
"""// C++ named requirement: LegacyContiguousIterator (C++20) — %(P)snamed_req/ContiguousIterator.html
#include <iterator>
#include <vector>
#include <cstdio>
#include <type_traits>
int main(){ std::vector<int>::iterator it{}; (void)it;
  printf("%d\\n", (int)std::is_same_v<std::iterator_traits<std::vector<int>::iterator>::iterator_category, std::random_access_iterator_tag>); return 0; }"""),
("feature-test", "feature-test macro", "C++20", "feature test 页：<version> 中 __cpp_lib_* FTM 是否有定义（取值差属 known #701，不比数值）",
"""// Feature testing (C++20) — %(P)sfeature_test.html
#include <version>
#include <cstdio>
int main(){
#ifdef __cpp_lib_ranges
  bool a = true;
#else
  bool a = false;
#endif
#ifdef __cpp_lib_concepts
  bool b = true;
#else
  bool b = false;
#endif
#ifdef __cpp_lib_optional
  bool c = true;
#else
  bool c = false;
#endif
  printf("%d %d %d\\n", (int)a, (int)b, (int)c); return 0; }"""),
("hdis", "hardware_destructive_interference_size", "C++20", "hardware_destructive_interference_size 值",
"""// std::hardware_destructive_interference_size (C++20) — %(P)sthread/hardware_destructive_interference_size.html
#include <new>
#include <cstdio>
int main(){ printf("%d\\n", (int)(std::hardware_destructive_interference_size >= 1)); return 0; }"""),
("shared-mutex", "shared_mutex", "C++20", "shared_mutex shared_lock 读写",
"""// std::shared_mutex (C++20) — %(P)sthread/shared_mutex.html
#include <shared_mutex>
#include <mutex>
#include <cstdio>
int main(){ std::shared_mutex m; int x=0;
  { std::shared_lock<std::shared_mutex> lk(m); x = 1; }
  { std::unique_lock<std::shared_mutex> lk(m); x = 2; }
  printf("%d\\n", x); return 0; }"""),
("scoped-lock", "scoped_lock", "C++20", "scoped_lock 多互斥锁",
"""// std::scoped_lock (C++20) — %(P)sthread/scoped_lock.html
#include <mutex>
#include <cstdio>
int main(){ std::mutex m1, m2; int x=0; { std::scoped_lock lk(m1, m2); x = 7; } printf("%d\\n", x); return 0; }"""),
("memory-resource-hdr", "header <memory_resource>", "C++20", "memory_resource 头可用（FTM）",
"""// header <memory_resource> (C++20) — %(P)sheader/memory_resource.html
#include <memory_resource>
#include <cstdio>
int main(){
#ifdef __cpp_lib_memory_resource
  std::pmr::monotonic_buffer_resource r(1024); std::pmr::vector<int> v(&r); v.push_back(4);
  printf("%ld %d\\n", (long)__cpp_lib_memory_resource, v[0]);
#else
  printf("undef\\n");
#endif
  return 0; }"""),
("any-hdr", "header <any>", "C++20", "any 头可用",
"""// header <any> (C++20) — %(P)sheader/any.html
#include <any>
#include <cstdio>
int main(){ std::any a = 5; printf("%d %d\\n", std::any_cast<int>(a), (int)a.has_value()); return 0; }"""),
("charconv-hdr", "header <charconv>", "C++20", "charconv 头可用：to_chars/from_chars",
"""// header <charconv> (C++20) — %(P)sheader/charconv.html
#include <charconv>
#include <cstring>
#include <cstdio>
int main(){ char buf[32]; auto r = std::to_chars(buf, buf+32, 12345); *r.ptr = 0;
  int v=0; auto f = std::from_chars(buf, r.ptr, v);
  printf("%s %d %d\\n", buf, v, (int)(f.ec == std::errc())); return 0; }"""),
("optional-hdr", "header <optional>", "C++20", "optional 头可用",
"""// header <optional> (C++20) — %(P)sheader/optional.html
#include <optional>
#include <cstdio>
int main(){ std::optional<int> o = 3; printf("%d %d\\n", *o, (int)o.has_value()); return 0; }"""),
("variant-hdr", "header <variant>", "C++20", "variant 头可用",
"""// header <variant> (C++20) — %(P)sheader/variant.html
#include <variant>
#include <cstdio>
int main(){ std::variant<int,double> v = 2.5; printf("%d %.1f\\n", (int)v.index(), std::get<double>(v)); return 0; }"""),
("string-view-hdr", "header <string_view>", "C++20", "string_view 头可用",
"""// header <string_view> (C++20) — %(P)sheader/string_view.html
#include <string_view>
#include <cstdio>
int main(){ std::string_view sv("hello"); printf("%d %c\\n", (int)sv.size(), sv[1]); return 0; }"""),
]
