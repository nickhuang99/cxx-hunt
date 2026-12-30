// std::pmr::get_default_resource (C++17): 初始为 new_delete_resource()，
// 可被 set_default_resource 改变，nullptr 设置恢复为 new_delete_resource。
#include <memory_resource>
#include <cstdio>

struct MyRes : std::pmr::memory_resource {
    void* do_allocate(std::size_t b, std::size_t a) override {
        return std::pmr::new_delete_resource()->allocate(b, a);
    }
    void do_deallocate(void* p, std::size_t b, std::size_t a) override {
        std::pmr::new_delete_resource()->deallocate(p, b, a);
    }
    bool do_is_equal(const std::pmr::memory_resource& o) const noexcept override {
        return this == &o;
    }
};

int main() {
    std::pmr::memory_resource* init = std::pmr::get_default_resource();
    std::printf("initial_is_new_delete=%d\n",
                (int)(init == std::pmr::new_delete_resource()));
    MyRes r;
    std::pmr::memory_resource* prev = std::pmr::set_default_resource(&r);
    std::printf("prev_was_init=%d now_is_r=%d\n",
                (int)(prev == init), (int)(std::pmr::get_default_resource() == &r));
    // get_default_resource 被 pmr 容器使用
    {
        std::pmr::polymorphic_allocator<int> a;   // 默认 = get_default_resource()
        std::printf("pa_res_is_r=%d\n", (int)(a.resource() == &r));
    }
    std::pmr::memory_resource* prev2 = std::pmr::set_default_resource(nullptr);
    std::printf("null_prev_is_r=%d null_resets_nd=%d\n",
                (int)(prev2 == &r),
                (int)(std::pmr::get_default_resource() == std::pmr::new_delete_resource()));
    return 0;
}
