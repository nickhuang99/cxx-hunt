// NEGATIVE: a class-specific operator delete whose second parameter is neither
// std::size_t nor the aligned placeholder ([class.free]/2-3 of C++14).
#include <cstddef>
struct Bad {
    static void operator delete(void* p, char) { (void)p; }
    static void* operator new(std::size_t n) { return ::operator new(n); }
};
int main() { Bad* b = new Bad; delete b; return 0; }
