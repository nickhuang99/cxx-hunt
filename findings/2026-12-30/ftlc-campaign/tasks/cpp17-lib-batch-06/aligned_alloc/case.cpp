// std::aligned_alloc (C++17, <cstdlib>) — 对齐分配。
#include <cstdlib>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>

int main() {
    void* p = std::aligned_alloc(64, 128);
    std::printf("p_nonnull=%d align64=%d\n", (int)(p != nullptr),
                (int)((uintptr_t)p % 64 == 0));
    std::memset(p, 0xAB, 128);
    std::printf("byte=%02x\n", ((unsigned char*)p)[127]);
    std::free(p);
    // 多种对齐
    for (size_t al : {8u, 16u, 32u, 256u}) {
        void* q = std::aligned_alloc(al, al * 2);
        std::printf("al=%zu ok=%d\n", al, (int)(q != nullptr && (uintptr_t)q % al == 0));
        std::free(q);
    }
    // 零大小 (实现定义是否返回空指针)
    void* z = std::aligned_alloc(16, 0);
    std::printf("zero_null=%d\n", (int)(z == nullptr));
    std::free(z);
    return 0;
}
