#include <sstream>
#include <iomanip>
#include <cstdio>
int main() {
    std::ostringstream a, b;
    a << std::setprecision(3) << 3.14159;
    b << std::fixed << std::setprecision(2) << 3.14159;
    std::printf("a=%s b=%s\n", a.str().c_str(), b.str().c_str());
    return 0;
}
