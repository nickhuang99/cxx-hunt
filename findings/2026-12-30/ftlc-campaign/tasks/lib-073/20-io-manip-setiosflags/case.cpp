#include <sstream>
#include <iomanip>
#include <cstdio>
int main() {
    std::ostringstream s;
    s << std::setiosflags(std::ios::hex | std::ios::showbase) << 255;
    std::printf("s=%s\n", s.str().c_str());
    return 0;
}
