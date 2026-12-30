// probe: class template argument deduction `std::less l;` is C++17 (P0091R3), not C++14
#include <functional>
int main() { std::less l; return l(1, 2) ? 0 : 1; }
