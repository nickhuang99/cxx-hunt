#include <array>
#include <iterator>
static_assert(std::size(std::array<int, 2>{}) == 3, "wrong size");
int main(){}
