// operator== and operator<=> for std::flat_multimap (P0429R9)
#include <flat_map>
#include <cstdio>
int main() {
    std::flat_multimap<int, int> a{{1, 10}, {1, 11}, {2, 20}};
    std::flat_multimap<int, int> b{{1, 10}, {1, 11}, {2, 20}};
    std::flat_multimap<int, int> c{{1, 10}, {1, 12}, {2, 20}};
    std::printf("eq=%d ne=%d\n", (int)(a == b), (int)(a != c));
    std::printf("lt=%d gt=%d le=%d ge=%d\n", (int)(a < c), (int)(a > c), (int)(a <= b), (int)(a >= b));
    auto ord = a <=> b;
    std::printf("spaceship_eq=%d\n", (int)(ord == 0));
    return 0;
}
