// FTLC C++17 language batch-04 · 01 Structured bindings (P0217R3, [dcl.struct.bind], 11.5.3)
// Why: decompose arrays / structs / tuple-likes into named references in one declaration;
//      `auto [a,b] = f()` replaces std::tie/std::get boilerplate and enables C++17-style range-for.
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/structured_binding.html
#include <cstdio>
#include <tuple>
#include <type_traits>
#include <utility>

#if !defined(__cpp_structured_bindings) || __cpp_structured_bindings < 201606L
#error "__cpp_structured_bindings (201606L) missing"
#endif

struct Point {
    int x;
    double y;
};

int sum_pair(const std::pair<int, int>& p) {
    auto [a, b] = p;  // copy binding to pair members
    return a + b;
}

int counter() {
    static int n = 0;
    return ++n;
}

int main() {
    // 1) array: copy binding, then reference binding (mutation visible)
    int arr[3] = {10, 20, 30};
    auto [a, b, c] = arr;
    std::printf("array %d %d %d\n", a, b, c);
    auto& [ra, rb, rc] = arr;
    rb = 99;
    std::printf("array_ref %d %d %d\n", arr[0], arr[1], arr[2]);

    // 2) struct data members; decltype of an unparenthesised binding is the member type
    auto [px, py] = Point{3, 4.5};
    static_assert(std::is_same<decltype(px), int>::value, "decltype(px) == int");
    static_assert(std::is_same<decltype(py), double>::value, "decltype(py) == double");
    static_assert(sizeof(px) == sizeof(int), "px size");
    std::printf("struct %d %.1f\n", px, py);

    // 3) tuple-like std::tuple (std::tuple_size / std::tuple_element / std::get path)
    std::tuple<int, double, char> t(1, 2.5, 'z');
    auto [ti, td, tc] = t;
    static_assert(std::tuple_size<std::tuple<int, double, char>>::value == 3, "tuple_size");
    std::printf("tuple %d %.1f %c\n", ti, td, tc);

    // 4) pair + structured binding in range-for
    std::pair<int, int> parr[3] = {{1, 2}, {3, 4}, {5, 6}};
    int total = 0;
    for (const auto& [k, v] : parr) total += k * v;
    std::printf("range_for %d %d\n", total, sum_pair({7, 8}));

    // 5) binding onto reference members (referenced type is int&)
    int x = 1, y = 2;
    std::pair<int&, int&> pr(x, y);
    auto& [rx, ry] = pr;
    static_assert(std::is_same<decltype(rx), int&>::value, "decltype(rx) == int&");
    rx += 10;
    ry += 20;
    std::printf("ref %d %d\n", x, y);

    // 6) boundary: const array yields const elements (auto [..] copies, const auto& binds)
    const int carr[2] = {5, 6};
    const auto& [ca, cb] = carr;
    static_assert(std::is_same<decltype(ca), const int>::value, "const array elem");
    std::printf("const_array %d %d\n", ca, cb);

    // 7) C++17: one declaration statement may hold several structured bindings
    auto [p1, p2] = std::pair<int, int>{7, 8};
    auto [q1, q2] = Point{9, 1.5};
    std::printf("multi %d %d %d %.1f\n", p1, p2, q1, q2);

    // 8) evaluation once: initializer side effect happens exactly once
    auto [e1, e2] = std::pair<int, int>{counter(), counter()};
    std::printf("eval_once %d %d\n", e1 + e2, counter());
    return 0;
}
