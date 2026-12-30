// P0780R2 Pack-expansions in lambda init-captures (C++20)
// [why] C++14 init-captures could not expand a pack; C++20 allows
// [...xs = ts] / [&...xs = ts] (cppreference language/lambda.html capture
// grammar case 9/10; FTM __cpp_init_captures 201803L).
#include <cstdio>
#include <utility>

template <class... Ts>
int sum_by_value(Ts... ts) {
    auto l = [...xs = ts] { return (xs + ... + 0); };
    return l();
}

template <class... Ts>
int sum_by_ref(Ts... ts) {
    auto l = [&...xs = ts] { return (xs + ... + 0); };
    return l();
}

template <class... Ts>
int count_captured(Ts... ts) {
    // a pack expansion of move-only-like initializers: each element must be
    // held by value in the closure
    auto l = [...xs = std::move(ts)] { return sizeof...(xs); };
    return l();
}

int main() {
    int a = 1, b = 2, c = 3;
    std::printf("%d %d %d ", sum_by_value(1, 2, 3), sum_by_ref(a, b, c), count_captured(a, b, c));
    // nested lambda: pack expansion in an outer generic lambda's capture
    auto outer = []<class... Us>(Us... us) {
        return [...vs = us] { return (vs * ... * 1); }();
    };
    std::printf("%d\n", outer(2, 3, 4));
    return 0;
}
