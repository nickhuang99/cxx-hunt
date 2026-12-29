// P2280R4: using unknown pointers and references in constant expressions
// (DR against C++11: references to unknown objects may appear in constant expressions
//  when their identity is not observed).
#include <cstdio>
#include <type_traits>

template <typename T, std::size_t N>
constexpr std::size_t array_size(T (&)[N]) { return N; }

struct A {
    static constexpr int max() { return 99; }
    constexpr int size() const { return 3; }
};

void check(int const (&param)[3]) {
    constexpr auto s = array_size(param);   // reference to unknown bound -> OK since P2280R4
    static_assert(s == 3);
    std::printf("param_size=%zu\n", s);
}

void check2(A const& a) {
    constexpr int m = a.max();              // static member called through reference-to-unknown
    constexpr int sz = a.size();            // constexpr member not reading any member data
    static_assert(m == 99 && sz == 3);
    std::printf("m=%d sz=%d\n", m, sz);
}

void check3(double (&r)[5]) {
    constexpr auto n = array_size(r);
    static_assert(n == 5);
    std::printf("d=%zu\n", n);
}

int main() {
    int arr[3] = {1, 2, 3};
    double darr[5] = {};
    check(arr);
    check3(darr);
    A a;
    check2(a);
    return 0;
}
