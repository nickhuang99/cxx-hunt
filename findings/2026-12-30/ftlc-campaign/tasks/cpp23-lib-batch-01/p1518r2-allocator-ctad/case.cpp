// P1518R2 Non-deduction context for allocators in container deduction guides
#include <vector>
#include <string>
#include <memory>
#include <cstdio>
#include <cstddef>
template <class T> struct MyAlloc {
    using value_type = T;
    MyAlloc() = default;
    template <class U> MyAlloc(const MyAlloc<U>&) {}
    T* allocate(std::size_t n) { return std::allocator<T>{}.allocate(n); }
    void deallocate(T* p, std::size_t n) { std::allocator<T>{}.deallocate(p, n); }
    template<class U> bool operator==(const MyAlloc<U>&) const { return true; }
};
int main() {
    MyAlloc<int> a;
    // allocator must NOT be used to deduce the container's element type
    std::vector v{-1, 42, 7};
    std::vector v2(v.begin(), v.end(), a);
    static_assert(std::is_same_v<decltype(v2), std::vector<int, MyAlloc<int>>>);
    std::printf("%d %d\n", v[1], v2.size() == 3 ? v2[1] : -1);
    std::basic_string s("abc");
    static_assert(std::is_same_v<decltype(s), std::basic_string<char>>);
    std::printf("%s\n", s.c_str());
}
