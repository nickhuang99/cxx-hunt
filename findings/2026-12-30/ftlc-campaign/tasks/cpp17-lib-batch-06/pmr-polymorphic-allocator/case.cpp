// std::pmr::polymorphic_allocator (C++17, <memory_resource>).
#include <memory_resource>
#include <vector>
#include <string>
#include <cstdio>

struct CountingResource : std::pmr::memory_resource {
    int allocs = 0, deallocs = 0, bytes = 0;
    void* do_allocate(std::size_t b, std::size_t a) override {
        ++allocs; bytes += (int)b; return std::pmr::new_delete_resource()->allocate(b, a);
    }
    void do_deallocate(void* p, std::size_t b, std::size_t a) override {
        ++deallocs; std::pmr::new_delete_resource()->deallocate(p, b, a);
    }
    bool do_is_equal(const std::pmr::memory_resource& o) const noexcept override {
        return this == &o;
    }
};

int main() {
    CountingResource cr;
    {
        std::pmr::polymorphic_allocator<int> pa(&cr);
        std::pmr::vector<int> v(pa);
        v.reserve(16);
        for (int i = 0; i < 10; ++i) v.push_back(i);
        std::printf("size=%zu allocs_gt0=%d\n", v.size(), (int)(cr.allocs > 0));
        // polymorphic_allocator 比较: 同一资源相等
        std::pmr::polymorphic_allocator<int> pb(&cr);
        std::printf("eq_same_res=%d\n", (int)(pa == pb));
        CountingResource cr2;
        std::pmr::polymorphic_allocator<int> pc(&cr2);
        std::printf("eq_diff_res=%d\n", (int)(pa == pc));
        // 默认资源
        std::pmr::polymorphic_allocator<char> def;
        std::printf("default_res_ok=%d\n", (int)(def.resource() == std::pmr::get_default_resource()));
        // allocate/deallocate 直接调用
        int* p = pa.allocate(4);
        std::printf("direct_p=%d\n", (int)(p != nullptr));
        pa.deallocate(p, 4);
    }
    std::printf("deallocs_gt0=%d\n", (int)(cr.deallocs > 0));
    // string with pmr allocator
    CountingResource cr3;
    {
        std::pmr::string s("hello world, long enough string", &cr3);
        std::printf("str_len=%zu\n", s.size());
    }
    std::printf("str_freed=%d\n", (int)(cr3.deallocs > 0));
    return 0;
}
