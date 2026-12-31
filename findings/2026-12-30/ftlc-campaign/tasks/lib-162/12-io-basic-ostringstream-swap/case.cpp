#include <sstream>
#include <cstdio>
int main() {
    std::ostringstream a, b;
    a << "ab";
    b << "cd";
    a.swap(b);
    std::printf("a=%s b=%s\n", a.str().c_str(), b.str().c_str());
    return 0;
}
