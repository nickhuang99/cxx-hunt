// std::pmr::set_default_resource (C++17): 设置/恢复默认资源，返回旧值。
#include <memory_resource>
#include <cstdio>
#include <vector>

struct Counting : std::pmr::memory_resource {
    int all = 0;
    void* do_allocate(std::size_t b, std::size_t a) override {
        ++all; return std::pmr::new_delete_resource()->allocate(b, a);
    }
    void do_deallocate(void* p, std::size_t b, std::size_t a) override {
        std::pmr::new_delete_resource()->deallocate(p, b, a);
    }
    bool do_is_equal(const std::pmr::memory_resource& o) const noexcept override {
        return this == &o;
    }
};

int main() {
    std::pmr::memory_resource* old = std::pmr::get_default_resource();
    Counting c1, c2;
    std::pmr::memory_resource* p1 = std::pmr::set_default_resource(&c1);
    std::printf("p1_was_old=%d\n", (int)(p1 == old));
    std::pmr::memory_resource* p2 = std::pmr::set_default_resource(&c2);
    std::printf("p2_was_c1=%d\n", (int)(p2 == &c1));
    // 通过默认构造的 pmr 容器验证使用的是 c2
    {
        std::pmr::vector<int> v;
        v.push_back(1);
        std::printf("used_c2=%d used_c1=%d\n", (int)(c2.all > 0), (int)(c1.all > 0));
    }
    std::pmr::memory_resource* p3 = std::pmr::set_default_resource(nullptr);
    std::printf("p3_was_c2=%d back_to_nd=%d\n", (int)(p3 == &c2),
                (int)(std::pmr::get_default_resource() == std::pmr::new_delete_resource()));
    return 0;
}
