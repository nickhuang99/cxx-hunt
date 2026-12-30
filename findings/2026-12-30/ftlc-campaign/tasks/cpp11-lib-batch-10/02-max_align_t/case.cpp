// max_align_t (C++11, <cstddef>) — cppreference: cpp/types/max_align_t
// 引入动机：给出「任何标量类型对齐要求都不会更严」的对齐，用于对齐敏感存储。
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <type_traits>

static_assert(std::is_standard_layout<std::max_align_t>::value, "standard-layout");
static_assert(std::is_trivially_default_constructible<std::max_align_t>::value, "trivially default constructible");
static_assert(std::is_object<std::max_align_t>::value, "object type");

int main() {
    std::printf("alignof=%zu\n", alignof(std::max_align_t));
    static_assert(alignof(std::max_align_t) >= alignof(char), "char");
    static_assert(alignof(std::max_align_t) >= alignof(short), "short");
    static_assert(alignof(std::max_align_t) >= alignof(int), "int");
    static_assert(alignof(std::max_align_t) >= alignof(long), "long");
    static_assert(alignof(std::max_align_t) >= alignof(long long), "ll");
    static_assert(alignof(std::max_align_t) >= alignof(float), "float");
    static_assert(alignof(std::max_align_t) >= alignof(double), "double");
    static_assert(alignof(std::max_align_t) >= alignof(long double), "ldouble");
    static_assert(alignof(std::max_align_t) >= alignof(void *), "ptr");
    static_assert(alignof(std::max_align_t) >= alignof(std::nullptr_t), "nullptr_t");
    // malloc 返回指针对 max_align_t 对齐（cppreference Notes）
    void *p = std::malloc(sizeof(std::max_align_t) * 3 + 1);
    bool aligned = p != 0 && (reinterpret_cast<std::uintptr_t>(p) % alignof(std::max_align_t)) == 0;
    std::printf("malloc_aligned=%d\n", aligned ? 1 : 0);
    std::free(p);
    // 嵌套结构里 max_align_t 强制对齐
    struct S { char c; std::max_align_t m; };
    std::printf("offset_m=%d\n", (int)(offsetof(S, m) % alignof(std::max_align_t)));
    std::printf("size=%d\n", (int)(sizeof(std::max_align_t) % alignof(std::max_align_t) == 0));
    return 0;
}
