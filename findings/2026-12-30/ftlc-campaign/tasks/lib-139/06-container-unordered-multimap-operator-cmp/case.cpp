#include <unordered_map>
#include <string>
#include <cstdio>
int main() {
    std::unordered_multimap<int, std::string> a{{1, "x"}, {1, "y"}}, b{{1, "y"}, {1, "x"}};
    std::printf("eq=%d ne=%d\n", (int)(a == b), (int)(a != b));
    return 0;
}
