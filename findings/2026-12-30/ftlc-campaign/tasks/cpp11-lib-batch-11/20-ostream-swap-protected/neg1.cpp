#include <iostream>
#include <sstream>
int main() {
    std::ostringstream s;
    std::cout.swap(s);   // must be rejected: basic_ostream::swap is protected
    return 0;
}
