#include <sstream>
#include <string>
#include <cstdio>
int main() {
    std::ostringstream a;
    a << "val=" << 42;
    std::ostringstream b;
    b = std::move(a);
    std::printf("%s\n", b.str().c_str());
    return 0;
}
