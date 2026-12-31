
#include <type_traits>

struct A {
    template<typename T, typename std::enable_if<std::is_same<T,int>::value,int>::type = 0>
    operator T() { return static_cast<T>(1); }
};

int main() {
    int x = 1;
    A a;
    return x + a;
}
