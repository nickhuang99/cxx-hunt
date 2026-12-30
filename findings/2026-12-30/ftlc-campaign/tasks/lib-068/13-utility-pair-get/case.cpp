#include <utility>
#include <string>
#include <cstdio>
int main() {
    std::pair<int, std::string> p(1, "x");
    std::get<0>(p) = 2;
    int i = std::get<0>(p);
    std::string s = std::get<1>(p);
    std::printf("i=%d s=%s\n", i, s.c_str());
    return 0;
}
