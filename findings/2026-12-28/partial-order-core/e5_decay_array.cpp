// decay_t and <=> on pointers: [expr.spaceship]/6 (6.3) result is UNSPECIFIED
// when the two pointers do not compare equal and neither compares greater.
// Array/function decay happens before <=> (usual conversions, [expr.spaceship]/1).
#include <compare>
#include <iostream>
#include <type_traits>

int main() {
    int a[3] = {1, 2, 3};
    int b[3] = {4, 5, 6};
    int* p = a; int* q = b;
    // decay: int[3] -> int*   (array-to-pointer conversion)
    std::cout << std::boolalpha
              << "decay_t<decltype(a)> is int*: " << std::is_same_v<std::decay_t<decltype(a)>, int*> << '\n'
              << "decay_t<const int&> is int    : " << std::is_same_v<std::decay_t<const int&>, int> << '\n'
              << "decltype(p <=> q) == strong_ordering: "
              << std::is_same_v<decltype(p <=> q), std::strong_ordering> << '\n';
    // p <=> q for unrelated objects: result unspecified ([expr.spaceship]/6.3) -- can't assert a value
    std::cout << "(p <=> q) < 0 : " << ((p <=> q) < 0) << "   (unspecified value; only same-array order is defined)\n";
    int* q2 = a;  // same array
    std::cout << "same-array p <=> (a+2) < 0 : " << ((p <=> (a + 2)) < 0) << '\n';
}
