// (7) operator<=>(multimap) is C++20 ([container.ops]); under -std=c++17 the <=> token itself is not C++17 syntax
#include <map>
#include <cstdio>
int main() { std::multimap<int, int> m1{{1, 1}}, m2{{1, 2}}; auto d = (m1 <=> m2); std::printf("%d\n", (int)(d < 0)); return 0; }
