# 2027-01-02 新 C++23 缺陷 6 条（候选，-std=c++23 -O0 三方实测 ftlc 0.5.11 / g++ 16.2.0 / clang++ 22.1.8；查重 0 命中；godbolt 200）

1. **std::as_bytes / as_writable_bytes accept span<volatile int>**（缺 is_volatile_v 约束）
   rc: ftlc 0 · gcc 1 · clang 1 · godbolt https://godbolt.org/z/cdEoYd9nY
2. **std::optional<const MoveOnly> o({0,0}) rejected**（LWG 3886：const 值类型的 converting ctor）
   rc: ftlc 1 ("no matching constructor for call to 'std::optional<const MoveOnly>(int, int)'") · gcc 0 · clang 0 · godbolt https://godbolt.org/z/MdYYGv1P8
3. **shared_ptr<int> ctor with deleter `void operator()(int*&) &` rejected**（deleter 以左值引用收参数）
   rc: ftlc 1 ("cannot bind non-const lvalue reference of type 'int*&' to an rvalue of type 'int*'") · gcc 0 · clang 0 · godbolt https://godbolt.org/z/vEqssqzKn
4. **shared_ptr<void>::operator=<void>(p) rejected**（DR 541 同类型模板赋值）
   rc: ftlc 1 ("no matching member template") · gcc 0 · clang 0 · godbolt https://godbolt.org/z/YePxPfEa4
5. **is_nothrow_constructible_v<span<int>, int*, size_t> is false**（span 的 (It, size_type) / 指针 ctor 的 noexcept 未反映）
   变体：`is_nothrow_constructible_v<span<int>, int*, int*>` 亦 false；`is_constructible_v` 为 true → noexcept 属性丢失。
   rc: ftlc 1 (static_assert failed) · gcc 0 · clang 0 · godbolt https://godbolt.org/z/qPTscq9db
6. **overloaded{std::bind_front(f1,1), std::bind_front(f2,2)} call ambiguous**（libstdc++ PR 116038，bind_front 闭包 operator() 推导/重载解析）
   rc: ftlc 1 ("call to 'operator()' is ambiguous") · gcc 0 · clang 0 · godbolt https://godbolt.org/z/x8zq3h4KE

## 追加候选 #7（libstdc++ bind/cv_quals_3）
7. **std::is_bind_expression_v<const volatile bind wrapper> 为 false**（cv 限定的 bind 表达式应仍是 bind expression，[func.bind.isbind]）
   ```cpp
   #include <functional>
   struct X { void operator()() {} };
   int main(){ volatile auto b1 = std::bind(X()); static_assert(std::is_bind_expression<decltype(b1)>::value); }
   ```
   rc: ftlc 1 (static_assert failed) · gcc 0 · clang 0. godbolt https://godbolt.org/z/PG5b8K416
   （同 cv_quals_3：const 也失败。）
