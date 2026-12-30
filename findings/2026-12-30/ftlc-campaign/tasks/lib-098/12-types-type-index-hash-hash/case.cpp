#include <typeindex>
#include <cstdio>
int main() {
    std::type_index t1(typeid(int)), t2(typeid(double));
    std::hash<std::type_index> h;
    std::printf("hash_det=%d ne=%d\n", (int)(h(t1) == h(std::type_index(typeid(int)))), (int)(t1 != t2));
    return 0;
}
