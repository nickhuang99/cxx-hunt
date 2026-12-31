#include <sstream>
#include <string>
#include <cstdio>
int main() {
    std::istringstream a("1 2");
    std::istringstream b("3 4 5");
    a.swap(b);
    int x = 0;
    a >> x;
    std::printf("x=%%d done=%%d\n", x, (int)(a.str().size() == 5));
    return 0;
}
