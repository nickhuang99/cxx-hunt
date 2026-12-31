#include <type_traits>
#include <cstdio>
struct B { int b; };
struct D : B { int d; };            // standard-layout derived
struct F { int f; };
struct E : B, F { int e; };         // non-standard-layout
int main() {
    std::printf("BD=%d BE=%d intInt=%d\n",
        (int)std::is_pointer_interconvertible_base_of_v<B, D>,
        (int)std::is_pointer_interconvertible_base_of_v<B, E>,
        (int)std::is_pointer_interconvertible_base_of_v<int, int>);
    return 0;
}
