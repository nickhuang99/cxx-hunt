#include <typeinfo>
#include <cstdio>
int main() {
    std::size_t a = typeid(int).hash_code(), b = typeid(double).hash_code();
    std::printf("nonempty=%d\n", (int)(a != 0 || b != 0));
    return 0;
}
