// std::pmr::memory_resource (C++17, <memory_resource>): 抽象接口 + 三个标准资源。
#include <memory_resource>
#include <cstdio>
#include <cstddef>
#include <vector>

struct FixedResource : std::pmr::memory_resource {
    alignas(std::max_align_t) unsigned char buf[4096];
    std::size_t used = 0;
    void* do_allocate(std::size_t b, std::size_t a) override {
        // 简化: 按 max_align_t 对齐
        used = (used + a - 1) / a * a;
        void* p = buf + used;
        used += b;
        return p;
    }
    void do_deallocate(void* p, std::size_t, std::size_t) override {
        std::printf("dealloc %d\n", (int)(p != nullptr));
    }
    bool do_is_equal(const std::pmr::memory_resource& o) const noexcept override {
        return this == &o;
    }
};

int main() {
    FixedResource fr;
    std::pmr::memory_resource* res = &fr;
    void* p = res->allocate(64, 16);
    std::printf("fits=%d align16=%d\n",
                (int)((unsigned char*)p >= fr.buf && (unsigned char*)p < fr.buf + 4096),
                (int)((std::uintptr_t)p % 16 == 0));
    res->deallocate(p, 64, 16);
    p = res->allocate(32, 8);
    res->deallocate(p, 32, 8);
    // 标准资源: new_delete / null / monotonic / synchronized_pool / unsynchronized_pool
    auto* nd = std::pmr::new_delete_resource();
    auto* nl = std::pmr::null_memory_resource();
    void* n1 = nd->allocate(64, 8);
    std::printf("nd_nonnull=%d nl_nonnull=%d\n", (int)(n1 != nullptr), (int)(nl != nullptr));
    nd->deallocate(n1, 64, 8);
    try {
        nl->allocate(8, 8);    // null 资源分配 -> std::bad_alloc
        std::printf("no-throw\n");
    } catch (const std::bad_alloc&) {
        std::printf("bad_alloc\n");
    }
    std::pmr::monotonic_buffer_resource mb(1024);
    std::pmr::vector<int> v(&mb);
    v.push_back(1); v.push_back(2);
    std::printf("mono_size=%zu\n", v.size());
    // is_equal: 相同对象
    std::printf("is_equal_self=%d is_equal_other=%d\n",
                (int)res->is_equal(fr),
                (int)res->is_equal(*nd));
    // synchronized_pool_resource / unsynchronized_pool_resource
    std::pmr::unsynchronized_pool_resource up;
    void* q = up.allocate(32, 8);
    std::printf("pool_ok=%d\n", (int)(q != nullptr));
    up.deallocate(q, 32, 8);
    return 0;
}
