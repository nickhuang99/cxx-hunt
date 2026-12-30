#include <sstream>
#include <cstdio>
int main() {
    std::stringstream a, b;
    a << "AAA";
    b << "BB";
    a.swap(b);
    std::printf("a=%%s b=%%s\n", a.str().c_str(), b.str().c_str());
    return 0;
}
