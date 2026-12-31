#include <any>
#include <string>
#include <cstdio>
int main() {
    std::any a = std::make_any<int>(7);
    std::any b = std::make_any<std::string>(3, 'x');
    std::printf("a=%d b=%s\n", std::any_cast<int>(a), std::any_cast<std::string>(b).c_str());
    return 0;
}
