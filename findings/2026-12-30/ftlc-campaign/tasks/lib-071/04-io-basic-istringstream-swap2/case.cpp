#include <sstream>
#include <utility>
#include <cstdio>
int main() {
    std::istringstream a("1");
    std::istringstream b("2 3");
    using std::swap;
    swap(a, b);
    int x = 0;
    a >> x;
    std::printf("x=%%d sz=%%zu\n", x, a.str().size());
    return 0;
}
