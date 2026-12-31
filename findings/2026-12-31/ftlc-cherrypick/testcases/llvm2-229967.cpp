#include <cstdio>
struct B0 { char a[1]; };
struct B1 { char b[1]; };
struct D : B0, B1 { char z[1]; };
D d;
int main() {
    std::printf("%zu %zu %zu %zu\n",
        __builtin_object_size((B1 *)&d, 0), __builtin_object_size((B1 *)&d, 1),
        __builtin_object_size((B1 *)&d, 2), __builtin_object_size((B1 *)&d, 3));   // 2 3 2 3
}
