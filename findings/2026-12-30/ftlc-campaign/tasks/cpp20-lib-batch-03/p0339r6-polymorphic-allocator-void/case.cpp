// P0339R6 — polymorphic_allocator<> as a vocabulary type (C++20)
#include <cstdio>
#include <memory>
#include <memory_resource>
#include <string>
#include <vector>

int main() {
    // polymorphic_allocator<> has a default template argument (std::byte) since P0339
    std::pmr::polymorphic_allocator<> a;            // P0339R6: <> is the vocabulary spelling
    static_assert(std::is_same_v<std::pmr::polymorphic_allocator<>, std::pmr::polymorphic_allocator<std::byte>>);

    // polymorphic_allocator::new_object<T>() / delete_object (C++20)
    std::pmr::memory_resource* mr = std::pmr::get_default_resource();
    std::pmr::polymorphic_allocator<int> ai(mr);
    int* p = ai.new_object<int>(42);
    int got = *p;
    ai.delete_object(p);

    // pmr containers & propagation: vector with polymorphic_allocator
    std::pmr::vector<int> v{1, 2, 3};
    v.push_back(4);
    // polymorphic_allocator converts between specializations (P0339)
    std::pmr::polymorphic_allocator<> bare = v.get_allocator();
    bool same_res = (bare.resource() == mr);
    std::pmr::string s("hello");
    std::printf("got=%d vsize=%zu same_res=%d s=%s\n", got, v.size(), (int)same_res, s.c_str());
    return 0;
}
