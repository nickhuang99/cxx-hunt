// nullptr_t (C++11, <cstddef>) — cppreference: cpp/types/nullptr_t
// 引入动机：nullptr 是独立类型的空指针字面量，取代 0/NULL 的歧义重载问题。
#include <cstddef>
#include <cstdio>
#include <type_traits>
#include <cstdint>

static_assert(std::is_same<std::nullptr_t, decltype(nullptr)>::value, "nullptr_t == decltype(nullptr)");
static_assert(sizeof(std::nullptr_t) == sizeof(void *), "size == void*");
static_assert(!std::is_pointer<std::nullptr_t>::value, "not a pointer type");
static_assert(!std::is_member_pointer<std::nullptr_t>::value, "not a member pointer");
static_assert(std::is_fundamental<std::nullptr_t>::value, "fundamental");
static_assert(std::is_scalar<std::nullptr_t>::value, "scalar");
static_assert(std::is_null_pointer<std::nullptr_t>::value, "is_null_pointer");
static_assert(std::is_same<std::nullptr_t const, const decltype(nullptr)>::value, "cv");

void f(int) { std::printf("f(int)\n"); }
void f(int *) { std::printf("f(int*)\n"); }
int cls_m = 0;
struct C { int m; void mf() {} };

int main() {
    f(nullptr);              // 走 f(int*)，不歧义
    f(std::nullptr_t());
    f(0);                    // 0 是 int 字面量，走 f(int) — 这就是 nullptr 要解决的问题
    // 可隐式转换到任意指针 / 成员指针
    int *pi = nullptr;
    void (*fp)() = nullptr;
    int C::*pm = nullptr;
    void (C::*pmf)() = nullptr;
    std::printf("conv %d %d %d %d\n", pi == 0, fp == 0, pm == 0, pmf == 0);
    // 不能转换为整数（-1 作 int -> 不合法），但 nullptr 与 0 比较
    std::printf("eqnull %d %d\n", nullptr == pi, nullptr != &cls_m);
    // nullptr 作为模板实参
    std::printf("tmpl %d\n", (int)std::is_same<std::nullptr_t, decltype(nullptr)>::value);
    // bool 转换
    std::printf("bool %d %d\n", (bool)nullptr ? 1 : 0, nullptr ? 1 : 0);
    // 0 是空指针常量但类型是 int；nullptr 的类型是 nullptr_t
    std::printf("zero_type_int %d\n", (int)std::is_same<decltype(0), int>::value);
    return 0;
}
