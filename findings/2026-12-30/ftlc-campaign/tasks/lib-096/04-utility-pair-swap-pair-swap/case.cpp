#include <utility>
#include <string>
#include <cstdio>
int main() {
    std::pair<int, std::string> a(1, "x"), b(2, "y");
    a.swap(b);
    std::printf("a=%d,%s b=%d,%s\n", a.first, a.second.c_str(), b.first, b.second.c_str());
    return 0;
}
