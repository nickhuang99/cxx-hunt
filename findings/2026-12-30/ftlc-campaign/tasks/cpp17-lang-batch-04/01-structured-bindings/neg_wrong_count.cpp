// negative companion: identifier count must equal the structured binding size (S == 2, N == 3)
// C++17 [dcl.struct.bind]/3 "The number of identifiers ... must be equal to the structured binding size"
// Expected: compile error on all three compilers.
#include <utility>

int main() {
    auto [a, b, c] = std::pair<int, int>{1, 2};
    return a + b + c;
}
