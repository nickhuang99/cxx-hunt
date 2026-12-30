#include <iostream>
#include <sstream>
#include <utility>
int main() {
    std::ostringstream s;
    std::cout = std::move(s);   // must be rejected: move assignment is protected
    return 0;
}
