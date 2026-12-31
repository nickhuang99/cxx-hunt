#include <array>
constexpr std::array<int,2> a = {1, 2};
constexpr int x = a.at(5);
int main() { return x; }
