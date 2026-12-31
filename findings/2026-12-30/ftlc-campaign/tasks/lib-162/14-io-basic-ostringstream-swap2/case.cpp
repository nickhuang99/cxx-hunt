#include <sstream>
#include <utility>
#include <cstdio>
int main() {
    std::ostringstream a, b;
    a << "1";
    b << "22";
    using std::swap;
    swap(a, b);
    std::printf("a=%%s b=%%s\n", a.str().c_str(), b.str().c_str());
    return 0;
}
