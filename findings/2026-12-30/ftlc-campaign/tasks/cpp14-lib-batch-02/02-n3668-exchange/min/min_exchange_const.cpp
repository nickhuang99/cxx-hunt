#include <utility>
#include <cstdio>
// std::exchange(T&, U&&) requires a mutable lvalue T (obj = new_value must be assignable).
int main() {
    const int a = 5;
    int r = std::exchange(a, 9);   // obj is const int: ill-formed
    std::printf("r=%d a=%d\n", r, a);
    return 0;
}
