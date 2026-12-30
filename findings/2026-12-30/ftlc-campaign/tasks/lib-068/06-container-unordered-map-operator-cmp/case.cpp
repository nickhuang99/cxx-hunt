#include <unordered_map>
#include <string>
#include <cstdio>
int main() {
    std::unordered_map<std::string, int> a, b;
    a[std::string("x")] = 1; a[std::string("y")] = 2;
    b[std::string("y")] = 2; b[std::string("x")] = 1;
    bool eq = a == b;
    b[std::string("x")] = 9;
    std::printf("eq=%d ne=%d\n", (int)eq, (int)(a != b));
    return 0;
}
