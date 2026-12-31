#include <type_traits>
#include <cstdio>
struct T { int a; };
struct NT { int a; NT() : a(1) {} };
int main() {
    std::printf("T=%d NT=%d int=%d ptr=%d\n", (int)std::is_trivial<T>::value,
                (int)std::is_trivial<NT>::value, (int)std::is_trivial<int>::value,
                (int)std::is_trivial<int*>::value);
    return 0;
}
