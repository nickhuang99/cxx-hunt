#include <typeindex>
#include <typeinfo>
#include <cstdio>
int main() {
    std::type_index ti(typeid(int));
    const char* n = ti.name();
    std::printf("nonempty=%d\n", (int)(n != 0 && n[0] != '\0'));
    return 0;
}
