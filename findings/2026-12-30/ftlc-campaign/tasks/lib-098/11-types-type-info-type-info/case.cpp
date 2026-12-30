#include <typeinfo>
#include <cstdio>
struct A {}; struct B {};
int main() {
    const std::type_info& t = typeid(A);
    std::printf("named=%d ne=%d\n", (int)(t == typeid(A)), (int)(t != typeid(B)));
    return 0;
}
