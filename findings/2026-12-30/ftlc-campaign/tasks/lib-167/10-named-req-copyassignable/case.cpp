#include <type_traits>
#include <memory>
#include <cstdio>
struct C { C& operator=(const C&) { return *this; } };
int main() {
    std::printf("copyable=%d unique_ptr=%d\n",
                (int)std::is_copy_assignable<C>::value,
                (int)std::is_copy_assignable<std::unique_ptr<int> >::value);
    return 0;
}
