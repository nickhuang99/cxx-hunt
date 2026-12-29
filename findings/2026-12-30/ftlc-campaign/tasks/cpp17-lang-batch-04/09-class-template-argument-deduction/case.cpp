// FTLC C++17 language batch-04 · 09 Class template argument deduction (CTAD) (P0091R3, [over.match.class.deduct])
// Why: `std::pair p{1, 2.0};`, `std::vector v{1,2,3};`, `Box bx(42);` — deduce class template
//      arguments from constructor arguments (implicitly generated + user-defined deduction guides).
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/class_template_argument_deduction.html
#include <cstdio>
#include <iterator>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

#if !defined(__cpp_deduction_guides) || __cpp_deduction_guides < 201703L
#error "__cpp_deduction_guides (201703L) missing"
#endif

// 1) implicit deduction guides from constructors
template <class T>
struct Box {
    T v;
    Box(T x) : v(x) {}
    T get() const { return v; }
};

// 2) cppreference's container example with a user-defined deduction guide
template <class T>
struct container {
    T val = T();
    container(T v) : val(v) {}
    template <class Iter>
    container(Iter b, Iter e) : val(*b + *(e - 1)) {}
};
template <class Iter>
container(Iter b, Iter e) -> container<typename std::iterator_traits<Iter>::value_type>;

// 3) a template constructor: class parameter T plus its own U
template <class T>
struct D {
    T t = T();
    template <class U>
    D(U, T) {}
};

// 4) an explicit constructor stops copy-initialization CTAD (cppreference case #1/#2)
template <class T>
struct E {
    T v;
    explicit E(const T& x) : v(x) {}
};

int main() {
    // implicit guides
    Box bx(42);
    Box<double> bd = Box(2.5);
    static_assert(std::is_same<decltype(bx), Box<int>>::value, "Box<int> deduces");
    static_assert(std::is_same<decltype(bd), Box<double>>::value, "Box<double> deduces");
    std::printf("box %d %.1f\n", bx.get(), bd.get());

    // standard library CTAD (C++17 library): pair, tuple, vector
    std::pair p(1, 2.5);
    std::tuple t(1, 2.5, 'c');
    std::vector v{1, 2, 3};
    static_assert(std::is_same<decltype(p), std::pair<int, double>>::value, "pair CTAD");
    static_assert(std::is_same<decltype(t), std::tuple<int, double, char>>::value, "tuple CTAD");
    static_assert(std::is_same<decltype(v), std::vector<int>>::value, "vector CTAD");
    std::printf("std %d %.1f %d %d %d\n", p.first, p.second, std::get<0>(t), (int)std::get<1>(t),
                (int)v.size());

    // user-defined deduction guide: iterator value_type from a pointer pair
    int arr[3] = {5, 6, 7};
    container c(arr, arr + 3);
    static_assert(std::is_same<decltype(c), container<int>>::value, "container guide");
    std::printf("guide %d\n", c.val);

    // template constructor: T deduced from the second argument
    D d{(int*)0, (char*)0};
    static_assert(std::is_same<decltype(d), D<char*>>::value, "D<char*>");
    std::printf("template_ctor %d\n", (int)sizeof(d.t));

    // explicit constructor still works in direct-initialization CTAD
    E e{5};
    static_assert(std::is_same<decltype(e), E<int>>::value, "E<int>");
    std::printf("explicit %d\n", e.v);

    // copy deduction candidate: CTAD from a same-type object
    Box copy_of_bx = bx;
    static_assert(std::is_same<decltype(copy_of_bx), Box<int>>::value, "copy deduction candidate");
    std::printf("copy %d\n", copy_of_bx.get());
    return 0;
}
