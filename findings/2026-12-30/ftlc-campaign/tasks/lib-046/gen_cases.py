STD = 'C++17'
P = '/mnt/sda3/diabloforum/cpp-20250209/en/cpp/'
CASES = [
("tuple-element", "tuple_element", "C++17", "tuple_element_t 与 tuple_element<i,T>::type",
"""// std::tuple_element (C++17) — %(P)sutility/tuple_element.html
#include <tuple>
#include <type_traits>
#include <cstdio>
int main(){ using T = std::tuple<int, double, char>;
  printf("%d %d\\n", (int)std::is_same<std::tuple_element<1, T>::type, double>::value,
    (int)std::is_same<std::tuple_element_t<2, T>, char>::value); return 0; }"""),
("tuple-deduction", "tuple deduction guides", "C++17", "tuple CTAD",
"""// deduction guides for std::tuple (C++17) — %(P)sutility/tuple/deduction_guides.html
#include <tuple>
#include <type_traits>
#include <cstdio>
int main(){ std::tuple t{1, 2.5, 'a'};
  printf("%d %d\\n", (int)std::is_same<decltype(t), std::tuple<int,double,char>>::value, std::get<0>(t)); return 0; }"""),
("pair-deduction", "pair deduction guides", "C++17", "pair CTAD",
"""// deduction guides for std::pair (C++17) — %(P)sutility/pair/deduction_guides.html
#include <utility>
#include <type_traits>
#include <cstdio>
int main(){ std::pair p{1, 2.5}; printf("%d %d\\n", (int)std::is_same<decltype(p), std::pair<int,double>>::value, p.first); return 0; }"""),
("text", "text library", "C++17", "文本库页：to_string/stoi",
"""// Text processing library (C++17) — %(P)sstring.html
#include <string>
#include <cstdio>
int main(){ std::string s = std::to_string(42); int v = std::stoi(s + "7"); printf("%s %d\\n", s.c_str(), v); return 0; }"""),
("move-if-noexcept", "move_if_noexcept", "C++17", "move_if_noexcept 对可拷贝不可移动类型返回 const&",
"""// std::move_if_noexcept (C++17) — %(P)sutility/move_if_noexcept.html
#include <utility>
#include <type_traits>
#include <cstdio>
struct A { A()=default; A(const A&)=default; A(A&&) noexcept = default; };
struct B { B()=default; B(const B&)=default; B(B&&) noexcept(false) {} };
int main(){ A a; B b;
  printf("%d %d\\n", (int)std::is_same<decltype(std::move_if_noexcept(a)), A&&>::value,
    (int)std::is_same<decltype(std::move_if_noexcept(b)), B&&>::value); return 0; }"""),
("path-swap2", "swap(filesystem::path)", "C++17", "非成员 swap(filesystem::path)",
"""// std::swap(std::filesystem::path) (C++17) — %(P)sfilesystem/path/swap2.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::path a("x"), b("y/z"); swap(a, b); printf("%s %s\\n", a.string().c_str(), b.string().c_str()); return 0; }"""),
("piecewise-construct", "piecewise_construct", "C++17", "piecewise_construct 构造 pair",
"""// std::piecewise_construct (C++17) — %(P)sutility/piecewise_construct.html
#include <utility>
#include <tuple>
#include <string>
#include <cstdio>
int main(){ std::pair<std::string, int> p(std::piecewise_construct, std::forward_as_tuple(2, 'a'), std::forward_as_tuple(7));
  printf("%s %d\\n", p.first.c_str(), p.second); return 0; }"""),
("function-deduction", "function deduction guides", "C++17", "std::function CTAD",
"""// deduction guides for std::function (C++17) — %(P)sutility/functional/function/deduction_guides.html
#include <functional>
#include <cstdio>
int add(int a, int b){ return a + b; }
int main(){ std::function f = add; printf("%d\\n", f(2, 3)); return 0; }"""),
("function-uses-allocator", "uses_allocator<function>", "C++17", "uses_allocator_v<std::function>",
"""// std::uses_allocator<std::function> (C++17) — %(P)sutility/functional/function/uses_allocator.html
#include <functional>
#include <memory>
#include <cstdio>
int main(){ printf("%d\\n", (int)std::uses_allocator<std::function<void()>, std::allocator<int>>::value); return 0; }"""),
("reference-wrapper-cmp", "reference_wrapper::operator cmp", "C++17", "reference_wrapper 没有比较运算符（C++17）→ 用 get() 比较",
"""// reference_wrapper comparison (C++17) — %(P)sutility/functional/reference_wrapper/operator_cmp.html
#include <functional>
#include <cstdio>
int main(){ int x = 3, y = 3; std::reference_wrapper<int> a(x), b(y);
  printf("%d\\n", (int)(a.get() == b.get())); return 0; }"""),
("tuple-ignore", "ignore", "C++17", "std::ignore 与 tie 解构",
"""// std::ignore (C++17) — %(P)sutility/tuple/ignore.html
#include <tuple>
#include <cstdio>
int main(){ int a=0, b=0; std::tie(a, std::ignore, b) = std::make_tuple(1, 2, 3);
  printf("%d %d\\n", a, b); return 0; }"""),
("memory", "memory library", "C++17", "内存库页：allocator/addressof",
"""// Memory management library (C++17) — %(P)smemory.html
#include <memory>
#include <cstdio>
int main(){ std::allocator<int> a; int* p = a.allocate(1); a.construct(p, 9); int v = *p;
  a.destroy(p); a.deallocate(p, 1); int x = 5;
  printf("%d %d\\n", v, (int)(std::addressof(x) == &x)); return 0; }"""),
("c-realloc", "realloc", "C++17", "std::realloc 增大块保内容",
"""// std::realloc (C++17) — %(P)smemory/c/realloc.html
#include <cstdlib>
#include <cstring>
#include <cstdio>
int main(){ void* p = std::malloc(4); std::memcpy(p, "ab\\0", 3);
  p = std::realloc(p, 8); char* c = static_cast<char*>(p);
  printf("%s %d\\n", c, (int)(std::realloc(p, 0) == nullptr)); std::free(p); return 0; }"""),
("enable-shared-from-this", "enable_shared_from_this", "C++17", "shared_from_this 返回同控制块",
"""// std::enable_shared_from_this (C++17) — %(P)smemory/enable_shared_from_this/shared_from_this.html
#include <memory>
#include <cstdio>
struct S : std::enable_shared_from_this<S> { int v = 4; };
int main(){ auto p = std::make_shared<S>(); auto q = p->shared_from_this();
  printf("%d %ld\\n", q->v, (long)p.use_count()); return 0; }"""),
("nothrow-t", "nothrow_t", "C++17", "std::nothrow 与 nothrow_t",
"""// std::nothrow_t (C++17) — %(P)smemory/new/nothrow_t.html
#include <new>
#include <cstdio>
int main(){ std::nothrow_t t; (void)t; int* p = new (std::nothrow) int(3); printf("%d\\n", *p); delete p; return 0; }"""),
("bad-array-new-length", "bad_array_new_length", "C++17", "bad_array_new_length 是 bad_alloc 派生",
"""// std::bad_array_new_length (C++17) — %(P)smemory/new/bad_array_new_length.html
#include <new>
#include <type_traits>
#include <cstdio>
int main(){ printf("%d %d\\n", (int)std::is_base_of<std::bad_alloc, std::bad_array_new_length>::value,
  (int)std::is_default_constructible<std::bad_array_new_length>::value); return 0; }"""),
("raw-storage-iterator-deref", "raw_storage_iterator::operator*", "C++17", "raw_storage_iterator 写入与解引用",
"""// std::raw_storage_iterator::operator* (C++17) — %(P)smemory/raw_storage_iterator/operator*.html (本地镜像缺页，按页面主题)
#include <memory>
#include <cstdio>
int main(){ alignas(int) unsigned char buf[sizeof(int)];
  std::raw_storage_iterator<int*, int> it(reinterpret_cast<int*>(buf));
  *it = 42; ++it; printf("%d\\n", *reinterpret_cast<int*>(buf)); return 0; }"""),
("shared-ptr-hash", "hash<shared_ptr>", "C++17", "hash<shared_ptr<T>> 存在",
"""// std::hash<std::shared_ptr> (C++17) — %(P)smemory/shared_ptr/hash.html
#include <memory>
#include <functional>
#include <cstdio>
int main(){ auto p = std::make_shared<int>(1); std::hash<std::shared_ptr<int>> h;
  printf("%d\\n", (int)(h(p) == h(p))); return 0; }"""),
("shared-ptr-deref", "shared_ptr::operator*", "C++17", "shared_ptr operator*/->",
"""// std::shared_ptr::operator* (C++17) — %(P)smemory/shared_ptr/operator*.html (本地镜像缺页，按页面主题)
#include <memory>
#include <cstdio>
struct S { int v; };
int main(){ auto p = std::make_shared<S>(S{7}); printf("%d %d\\n", (*p).v, p->v); return 0; }"""),
("scoped-allocator-cmp", "scoped_allocator_adaptor::operator cmp", "C++17", "scoped_allocator_adaptor 相等比较",
"""// std::scoped_allocator_adaptor::operator== (C++17) — %(P)smemory/scoped_allocator_adaptor/operator_cmp.html
#include <scoped_allocator>
#include <memory>
#include <cstdio>
int main(){ using A = std::scoped_allocator_adaptor<std::allocator<int>>;
  A a, b; printf("%d\\n", (int)(a == b)); return 0; }"""),
]
