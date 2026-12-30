#include <typeinfo>
#include <cstdio>
int main() {
    const std::type_info& a = typeid(int);
    const std::type_info& b = typeid(double);
    bool ab = a.before(b), ba = b.before(a);
    std::printf("exactly_one=%d self_false=%d\n", (int)(ab != ba), (int)(a.before(a)));
    return 0;
}
