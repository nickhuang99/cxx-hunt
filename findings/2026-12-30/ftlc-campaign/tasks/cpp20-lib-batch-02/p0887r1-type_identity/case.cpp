#include <type_traits>
#include <iostream>

static_assert(std::is_same_v<std::type_identity_t<int>, int>);
static_assert(std::is_same_v<std::type_identity<int>::type, int>);
static_assert(std::is_same_v<std::type_identity_t<const int&>, const int&>);

template <class T>
T&& forward_like(std::type_identity_t<T>&, T&& v) { return static_cast<T&&>(v); }

// type_identity as a non-deduced context: two args must agree
template <class T>
int same(std::type_identity_t<T>, T) { return 1; }

int main() {
    int x = 5;
    std::cout << same<int>(1, 2) << " " << forward_like<int>(x, 42) << "\n";
    return 0;
}
