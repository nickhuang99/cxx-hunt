#include <typeinfo>
#include <cstdio>
int main() {
    std::size_t h = typeid(int).hash_code();
    std::printf("hash_same=%d\n", (int)(h == typeid(int).hash_code()));
    return 0;
}
