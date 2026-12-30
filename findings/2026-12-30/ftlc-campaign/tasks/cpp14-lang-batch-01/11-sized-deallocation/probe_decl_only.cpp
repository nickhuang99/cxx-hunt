#include <cstddef>
// Probe: merely declaring a class-specific operator delete whose second
// parameter is not std::size_t — gcc 16.2.0 and clang 23.1.7 accept the
// declaration (they diagnose only at a delete-expression site), ftlc accepts too.
struct Bad {
    static void operator delete(void* p, char) { (void)p; }
};
int main() { return 0; }
