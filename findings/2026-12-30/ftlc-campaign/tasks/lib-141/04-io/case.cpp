#include <iostream>
#include <sstream>
#include <cstdio>
int main() {
    std::ostringstream os;
    os << "n=" << 42;
    std::printf("%s\n", os.str().c_str());
    std::cout << "cout " << 7 << "\n";
    return 0;
}
