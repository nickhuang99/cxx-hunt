#include <ios>
#include <sstream>
#include <cstdio>
int main() {
    std::ostringstream os;
    os << std::hex << 255;
    printf("%s %d\n", os.str().c_str(), (int)std::ios::hex);
    return 0;
}
