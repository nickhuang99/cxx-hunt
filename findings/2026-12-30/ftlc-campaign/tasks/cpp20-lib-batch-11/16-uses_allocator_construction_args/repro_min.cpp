// minimal repro: P0591R4 uses-allocator construction path with the standard consumer
// std::scoped_allocator_adaptor — gcc/clang accept, ftlc rejects.
#include <memory>
#include <scoped_allocator>
#include <string>
int main() {
    std::scoped_allocator_adaptor<std::allocator<char>> sa;
    std::string s("hi", sa);
    return s.size() == 2 ? 0 : 1;
}
