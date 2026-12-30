#include <string>
#include <cstdio>
int main() {
    std::string a = std::to_string(-42);
    std::string b = std::to_string(3.5);
    std::string c = std::to_string(255u);
    std::printf("a=%s b=%s c=%s\n", a.c_str(), b.c_str(), c.c_str());
    return 0;
}
