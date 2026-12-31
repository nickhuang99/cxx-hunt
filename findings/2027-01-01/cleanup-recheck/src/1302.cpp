#include <sstream>
#include <string>
int main() {
    std::stringbuf a;
    std::stringbuf b(std::move(a), std::allocator<char>());
    (void)b;
    return 0;
}
