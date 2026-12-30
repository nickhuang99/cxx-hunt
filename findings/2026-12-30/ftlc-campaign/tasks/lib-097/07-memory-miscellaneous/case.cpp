#include <memory>
#include <cstdio>
#include <type_traits>
int main() {
    typedef std::pointer_traits<int*>::element_type E;
    typedef std::pointer_traits<int*>::difference_type D;
    std::printf("size=%d diff=%d\n", (int)sizeof(E), (int)sizeof(D));
    std::printf("rebind_ip=%d\n", (int)std::is_same<std::pointer_traits<int*>::rebind<double>, double*>::value);
    return 0;
}
