// P0784R7 constexpr std::allocator and related utilities (constexpr new/delete, construct_at, destroy_at)
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/allocator.html ; memory/construct_at.html
// Why: allow containers & allocator-based code to run fully at compile time.
#include <memory>
#include <cstddef>
#include <type_traits>
#include <cstdio>

constexpr int test_alloc() {
    std::allocator<int> a;
    int* p = a.allocate(3);
    std::construct_at(p, 10);
    std::construct_at(p + 1, 20);
    std::construct_at(p + 2, 30);
    int sum = p[0] + p[1] + p[2];
    std::destroy_at(p + 1);
    std::destroy_at(p + 2);
    std::destroy_at(p);
    a.deallocate(p, 3);
    return sum;
}
static_assert(test_alloc() == 60);

constexpr int test_new_array() {
    int* q = new int[4]{1,2,3,4};
    int s = q[0] + q[3];
    delete[] q;
    int* r = new int(5);
    s += *r;
    delete r;
    return s;
}
static_assert(test_new_array() == 10);

constexpr bool test_alloc_traits() {
    std::allocator<int> a;
    using T = std::allocator_traits<std::allocator<int>>;
    static_assert(std::is_same_v<T::value_type, int>);
    int* p = T::allocate(a, 1);
    T::construct(a, p, 99);
    bool ok = *p == 99;
    T::destroy(a, p);
    T::deallocate(a, p, 1);
    return ok;
}
static_assert(test_alloc_traits());

int main() {
    printf("%d %d %d %d\n", test_alloc(), test_new_array(), (int)test_alloc_traits(),
           (int)std::allocator_traits<std::allocator<int>>::is_always_equal::value);
    return 0;
}
