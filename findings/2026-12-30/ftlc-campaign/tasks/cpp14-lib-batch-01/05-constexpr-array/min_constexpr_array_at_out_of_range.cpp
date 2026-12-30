#include <array>
constexpr std::array<int, 3> a = {{1, 2, 3}};
constexpr int x = a.at(5);
int main() { return x; }
