#include <typeindex>
#include <typeinfo>
#include <cstdio>
int main() {
    std::type_index a(typeid(int)), b(typeid(char));
    std::printf("ne=%d lt=%d gt=%d le_self=%d ge_self=%d\n",
        (int)(a != b), (int)(a < b), (int)(a > b), (int)(a <= a), (int)(a >= a));
    return 0;
}
