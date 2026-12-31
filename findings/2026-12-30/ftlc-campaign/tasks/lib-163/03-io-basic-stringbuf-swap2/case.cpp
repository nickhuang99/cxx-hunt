#include <sstream>
#include <utility>
#include <cstdio>
int main() {
    std::stringbuf a(std::string("1"), std::ios::in);
    std::stringbuf b(std::string("22"), std::ios::in);
    using std::swap;
    swap(a, b);
    std::printf("a=%s b=%s\n", a.str().c_str(), b.str().c_str());
    return 0;
}
