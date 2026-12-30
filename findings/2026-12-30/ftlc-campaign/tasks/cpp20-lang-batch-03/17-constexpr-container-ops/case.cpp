#include <cstdio>
#include <memory>
#include <new>
#include <type_traits>
// P0784R7 constexpr container operations: constexpr allocator / construct_at / destroy_at
// / constexpr new+delete. (std::vector/std::string in constexpr needs libstdc++ >= 12
// headers with clang 23 here; measured separately in note_vectors.cpp.)
constexpr int construct_test() {
    std::allocator<int> a;
    int* p = a.allocate(3);
    std::construct_at(p, 10);
    std::construct_at(p + 1, 20);
    std::construct_at(p + 2, 30);
    int s = p[0] + p[1] + p[2];
    std::destroy_at(p + 2);
    a.deallocate(p, 3);
    return s;
}
constexpr int heap_test() {
    int* p = new int(5);
    int v = *p;
    delete p;
    int* arr = new int[3]{1, 2, 3};
    int w = arr[0] + arr[2];
    delete[] arr;
    return v + w;
}
static_assert(construct_test() == 60, "allocator/construct_at constexpr");
static_assert(heap_test() == 9, "new/delete constexpr");
static_assert(std::is_constant_evaluated());
int main() {
    std::printf("%d %d %d\n", construct_test(), heap_test(), (int)std::is_constant_evaluated());
    return 0;
}
