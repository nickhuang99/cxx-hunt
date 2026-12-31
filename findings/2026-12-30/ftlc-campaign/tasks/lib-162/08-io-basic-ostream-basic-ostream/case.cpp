#include <sstream>
#include <cstdio>
int main() {
    std::ostringstream s;
    s << "x";
    std::printf("before=%s\n", s.str().c_str());
    return 0;
}
