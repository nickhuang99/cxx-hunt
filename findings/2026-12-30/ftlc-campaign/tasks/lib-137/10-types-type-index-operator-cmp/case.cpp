#include <typeindex>
#include <typeinfo>
#include <cstdio>
int main() {
    std::type_index a(typeid(int)), b(typeid(int)), c(typeid(double));
    std::printf("eq=%d ne=%d lt=%d self_lt=%d\n",
        (int)(a == b), (int)(a != c), (int)(a < c), (int)(a < b));
    std::printf("gt=%d le=%d\n", (int)(c > a), (int)(a <= b));
    return 0;
}
