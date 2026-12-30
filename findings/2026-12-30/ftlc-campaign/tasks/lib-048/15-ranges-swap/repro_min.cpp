// std::ranges::swap is C++20 ([range.swap]) — not available in -std=c++14
#include <ranges>
#include <cstdio>
int main(){ int a=1,b=2; std::ranges::swap(a,b); return a==2?0:1; }
