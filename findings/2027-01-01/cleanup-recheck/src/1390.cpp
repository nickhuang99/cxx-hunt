#include <memory>
#include <scoped_allocator>
#include <string>
int main() {
    std::scoped_allocator_adaptor<std::allocator<char>> sa;
    std::string s("hi", sa);
    return s.size() == 2 ? 0 : 1;
}
