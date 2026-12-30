// (7) operator<=>(deque) is C++20; under -std=c++17 the <=> token itself is not C++17
#include <deque>
#include <cstdio>
int main() { std::deque<int> a{1, 2}, b{1, 3}; auto c = (a <=> b); std::printf("%d %d\n", (int)(c < 0), (int)(a < b)); return 0; }
