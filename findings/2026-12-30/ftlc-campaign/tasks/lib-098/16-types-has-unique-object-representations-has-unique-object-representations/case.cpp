#include <type_traits>
#include <cstdio>
int main() {
    std::printf("int=%d float=%d\n", (int)std::has_unique_object_representations<int>::value, (int)std::has_unique_object_representations<float>::value);
    return 0;
}
