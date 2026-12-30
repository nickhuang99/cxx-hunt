STD = 'C++17'
P = '/mnt/diabloforum/en/cpp/'
P = '/mnt/sda3/diabloforum/cpp-20250209/en/cpp/'
CASES = [
("packaged-task-deduction", "packaged_task deduction guides", "C++17", "packaged_task CTAD（C++17）：F 推导返回类型",
"""// deduction guides for std::packaged_task (C++17) — %(P)sthread/packaged_task/deduction_guides.html
#include <future>
#include <type_traits>
#include <cstdio>
struct Add { int operator()(int a) const { return a + 1; } };
int main(){ std::packaged_task<int()> t1([]{ return 1; });
  auto f1 = t1.get_future(); t1(); int v1 = f1.get();
  auto t2 = std::packaged_task(Add{}); auto f2 = t2.get_future(); t2(4);
  bool same = std::is_same<decltype(t2), std::packaged_task<int(int)>>::value;
  printf("%d %d %d\\n", v1, f2.get(), (int)same); return 0; }"""),
("recursive-mutex", "recursive_mutex", "C++17", "recursive_mutex 递归加锁",
"""// std::recursive_mutex (C++17) — %(P)sthread/recursive_mutex.html
#include <mutex>
#include <cstdio>
std::recursive_mutex m;
int f(int n){ std::lock_guard<std::recursive_mutex> g(m); return n<=0 ? 0 : n + f(n-1); }
int main(){ printf("%d\\n", f(4)); return 0; }"""),
("packaged-task-uses-allocator", "uses_allocator<packaged_task>", "C++17", "uses_allocator_v<packaged_task> 为 false",
"""// std::uses_allocator<std::packaged_task> (C++17) — %(P)sthread/packaged_task/uses_allocator.html
#include <future>
#include <memory>
#include <cstdio>
int main(){ printf("%d\\n", (int)std::uses_allocator<std::packaged_task<int()>, std::allocator<int>>::value); return 0; }"""),
("exception", "std::exception", "C++17", "std::exception what() 与派生",
"""// std::exception (C++17) — %(P)serror/exception.html
#include <exception>
#include <cstdio>
struct MyErr : std::exception { const char* what() const noexcept override { return "mine"; } };
int main(){ try { throw MyErr(); } catch (const std::exception& e) { printf("%s\\n", e.what()); } return 0; }"""),
("error-condition-hash", "hash<error_condition>", "C++17", "hash<error_condition> 存在并等于 error_code hash 同值异",
"""// std::hash<std::error_condition> (C++17) — %(P)serror/error_condition/hash.html
#include <system_error>
#include <functional>
#include <cstdio>
int main(){ std::error_condition e1(2, std::generic_category()), e2(2, std::generic_category());
  std::hash<std::error_condition> h; printf("%d %d\\n", (int)(h(e1) == h(e2)), (int)(e1 == e2)); return 0; }"""),
("header-string-view", "header <string_view>", "C++17", "<string_view> 头可用",
"""// header <string_view> (C++17) — %(P)sheader/string_view.html
#include <string_view>
#include <cstdio>
int main(){ std::string_view sv("abc"); printf("%zu %c\\n", sv.size(), sv.back()); return 0; }"""),
("header-cstddef", "header <cstddef>", "C++17", "<cstddef> 头：size_t/nullptr_t",
"""// header <cstddef> (C++17) — %(P)sheader.html
#include <cstddef>
#include <type_traits>
#include <cstdio>
int main(){ std::nullptr_t n = nullptr; (void)n; printf("%zu %d\\n", sizeof(std::size_t), (int)std::is_same<std::nullptr_t, decltype(nullptr)>::value); return 0; }"""),
("header-memory", "header <memory>", "C++17", "<memory> 头可用",
"""// header <memory> (C++17) — %(P)sheader/memory.html
#include <memory>
#include <cstdio>
int main(){ std::unique_ptr<int[]> p(new int[2]{1,2}); printf("%d\\n", p[1]); return 0; }"""),
("header-utility", "header <utility>", "C++17", "<utility> 头可用",
"""// header <utility> (C++17) — %(P)sheader/utility.html
#include <utility>
#include <cstdio>
int main(){ std::pair<int,int> p{1,2}; std::swap(p.first, p.second); printf("%d %d\\n", p.first, p.second); return 0; }"""),
("header-climits", "header <climits>", "C++17", "标准库头页：<climits> INT_MAX",
"""// header <climits> (C++17) — %(P)sheader.html
#include <climits>
#include <cstdio>
int main(){ printf("%d %d\\n", (int)(CHAR_BIT == 8), (int)(INT_MAX > 0)); return 0; }"""),
("any-swap2", "swap(std::any)", "C++17", "非成员 swap(std::any)",
"""// std::swap(std::any) (C++17) — %(P)sutility/any/swap2.html
#include <any>
#include <cstdio>
int main(){ std::any a = 1, b = 2; swap(a, b); printf("%d %d\\n", std::any_cast<int>(a), std::any_cast<int>(b)); return 0; }"""),
("make-any", "make_any", "C++17", "std::make_any 类型推导",
"""// std::make_any (C++17) — %(P)sutility/any/make_any.html
#include <any>
#include <string>
#include <cstdio>
int main(){ std::any a = std::make_any<std::string>(3, 'x');
  printf("%s %d\\n", std::any_cast<std::string>(a).c_str(), (int)(std::any_cast<std::string*>(&a) != nullptr)); return 0; }"""),
("any-cast", "any_cast", "C++17", "any_cast 指针形式/失败抛 bad_any_cast",
"""// std::any_cast (C++17) — %(P)sutility/any/any_cast.html
#include <any>
#include <cstdio>
int main(){ std::any a = 5; int* p = std::any_cast<int>(&a);
  bool threw = false; try { std::any_cast<double>(a); } catch (const std::bad_any_cast&) { threw = true; }
  printf("%d %d\\n", p ? *p : -1, (int)threw); return 0; }"""),
("header-bit", "header <bit>", "C++17", "<bit> 头在 -std=c++17 下的可用性（C++20 头，标准列要求 C++20；此处记录三方实测）",
"""// header <bit> (C++17) — %(P)sheader/bit.html
#include <bit>
#include <cstdio>
int main(){ printf("%d\\n", (int)sizeof(unsigned)); return 0; }"""),
("max-digits10", "numeric_limits::max_digits10", "C++17", "max_digits10 取值",
"""// std::numeric_limits::max_digits10 (C++17) — %(P)stypes/numeric_limits/max_digits10.html
#include <limits>
#include <cstdio>
int main(){ printf("%d %d %d\\n", std::numeric_limits<float>::max_digits10, std::numeric_limits<double>::max_digits10, std::numeric_limits<int>::max_digits10); return 0; }"""),
("flt-eval-method", "FLT_EVAL_METHOD", "C++17", "FLT_EVAL_METHOD 宏",
"""// FLT_EVAL_METHOD (C++17) — %(P)stypes/climits/FLT_EVAL_METHOD.html
#include <cfloat>
#include <cstdio>
int main(){ printf("%d\\n", (int)(FLT_EVAL_METHOD >= 0)); return 0; }"""),
("header-cwctype", "header <cwctype>", "C++17", "<cwctype> 头：iswspace/towupper",
"""// header <cwctype> (C++17) — %(P)sheader/cwctype.html
#include <cwctype>
#include <cstdio>
int main(){ printf("%d %d\\n", (int)(std::iswspace(L' ') != 0), (int)(std::towupper(L'a') == L'A')); return 0; }"""),
("byte", "byte", "C++17", "std::byte 类型存在",
"""// std::byte (C++17) — %(P)stypes/byte.html
#include <cstddef>
#include <cstdio>
int main(){ std::byte b{3}; printf("%d\\n", (int)std::to_integer<unsigned>(b)); return 0; }"""),
("header-cstdio", "header <cstdio>", "C++17", "<cstdio> 头可用",
"""// header <cstdio> (C++17) — %(P)sheader/cstdio.html
#include <cstdio>
int main(){ char buf[16]; std::snprintf(buf, sizeof buf, "%d", 42); printf("%s\\n", buf); return 0; }"""),
("path-hash", "hash<filesystem::path>", "C++17", "hash<filesystem::path> 相等路径同哈希",
"""// std::hash<std::filesystem::path> (C++17) — %(P)sfilesystem/path/hash.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::path a("x/y"), b("x/y"), c("x/z"); std::hash<fs::path> h;
  printf("%d %d\\n", (int)(h(a) == h(b)), (int)(h(a) == h(c))); return 0; }"""),
]
