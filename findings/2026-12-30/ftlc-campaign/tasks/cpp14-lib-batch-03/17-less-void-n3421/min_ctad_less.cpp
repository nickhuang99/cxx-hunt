// min repro: class template argument deduction (C++17) accepted under -std=c++14
#include <functional>
int main() { std::less l; return l(1, 2) ? 0 : 1; }
