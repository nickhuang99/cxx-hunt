#include <any>
#include <string>
#include <cstdio>
int main() {
    std::any a = 1, b = std::string("s");
    std::swap(a, b);
    std::printf("a_is_str=%d b_int=%d\n", (int)(a.type() == typeid(std::string)), std::any_cast<int>(b));
    return 0;
}
