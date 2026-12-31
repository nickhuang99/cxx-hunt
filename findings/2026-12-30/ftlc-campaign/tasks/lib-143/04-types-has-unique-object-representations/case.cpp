#include <type_traits>
#include <cstdio>
struct A { int x; };
struct B { float f; };
int main() {
    std::printf("u=%d i=%d f=%d p=%d\n",
        (int)std::has_unique_object_representations_v<unsigned>,
        (int)std::has_unique_object_representations_v<int>,
        (int)std::has_unique_object_representations_v<float>,
        (int)std::has_unique_object_representations_v<int*>);
    (void)sizeof(A); (void)sizeof(B);
    return 0;
}
