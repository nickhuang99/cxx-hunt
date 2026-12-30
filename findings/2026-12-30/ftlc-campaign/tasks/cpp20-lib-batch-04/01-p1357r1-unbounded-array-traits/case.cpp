// P1357R1 Traits for (un)bounded arrays — std::is_bounded_array / std::is_unbounded_array
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is_array.html (types category)
// Why: detect array types that carry an extent / lack an extent, supporting generic code over arrays & pointers.
#include <type_traits>
#include <cstdio>

static_assert(std::is_bounded_array_v<int[3]>);
static_assert(std::is_bounded_array_v<const int[3]>);
static_assert(std::is_bounded_array_v<int[3][4]>);
static_assert(!std::is_bounded_array_v<int[]>);
static_assert(!std::is_bounded_array_v<int>);
static_assert(!std::is_bounded_array_v<int*>);

static_assert(std::is_unbounded_array_v<int[]>);
static_assert(std::is_unbounded_array_v<const volatile int[]>);
static_assert(!std::is_unbounded_array_v<int[3]>);
static_assert(std::is_unbounded_array_v<int[][4]>);  // outer extent unknown => unbounded
static_assert(!std::is_unbounded_array_v<int>);

template <class T> struct probe { static constexpr bool bounded = std::is_bounded_array_v<T>;
                                     static constexpr bool unbounded = std::is_unbounded_array_v<T>; };
// reference to array: trait expects array type, reference is NOT an array
static_assert(!std::is_bounded_array_v<int(&)[3]>);
static_assert(!std::is_unbounded_array_v<int(&)[]>);

int main() {
    printf("%d %d %d %d %d %d\n",
           (int)std::is_bounded_array_v<int[3]>,
           (int)std::is_bounded_array_v<int[3][4]>,
           (int)std::is_unbounded_array_v<int[]>,
           (int)std::is_unbounded_array_v<const int[]>,
           (int)std::is_bounded_array_v<int>,
           (int)std::is_unbounded_array_v<int(&)[]>);
    typedef int arr3[3];
    arr3 a = {1,2,3};
    printf("%zu %d\n", sizeof(a), (int)probe<arr3>::bounded);
    return 0;
}
