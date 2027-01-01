# 2027-01-02 新 C++23 缺陷 4 条（候选，-std=c++23 -O0 三方实测 ftlc 0.5.11 vs g++ 16.2.0 vs clang++ 22.1.8）

## #1 std::as_bytes / as_writable_bytes accept span<volatile int> (constraint is_volatile_v missing)

标准 [span.objectrep]/1,3：as_bytes 约束 is_volatile_v<ElementType> is false；as_writable_bytes 约束 is_const_v 且 is_volatile_v。ftlc 接受。

```cpp
#include <span>
int main() { std::span<volatile int> s; auto b = std::as_bytes(s); (void)b; }
```
rc: ftlc 0.5.11 = 0 (accepts) · g++ 16.2.0 = 1 (no matching function) · clang++ 22.1.8 = 1. godbolt https://godbolt.org/z/cdEoYd9nY

## #2 std::optional<const MoveOnly> o({0,0}) constructor rejects (const-qualified value type)

LWG 3886。ftlc 报 "no matching constructor for call to 'std::optional<const MoveOnly>(int, int)'"（rc 1），gcc/clang rc 0。

```cpp
#include <optional>
struct MoveOnly { MoveOnly(int,int){} MoveOnly(MoveOnly&&){} };
int main(){ std::optional<const MoveOnly> o({0,0}); (void)o; }
```
rc: ftlc 1 · gcc 0 · clang 0. godbolt https://godbolt.org/z/MdYYGv1P8

## #3 shared_ptr<int> constructor with deleter taking int*& (lvalue ref) rejects

```cpp
#include <memory>
struct D { void operator()(int*&) & {} };
std::shared_ptr<int> p(new int, D());
int main(){}
```
ftlc: "cannot bind non-const lvalue reference of type 'int*&' to an rvalue of type 'int*'" rc 1；gcc/clang rc 0.
godbolt https://godbolt.org/z/vEqssqzKn

## #4 shared_ptr<void>::operator=<void>(p) rejects (DR 541)

```cpp
#include <memory>
void f(){ std::shared_ptr<void> p; p.operator=<void>(p); }
int main(){ f(); }
```
ftlc "no matching member template" rc 1；gcc/clang rc 0. godbolt https://godbolt.org/z/YePxPfEa4
