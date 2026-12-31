#include <functional>
#include <cstdio>
int main() {
    std::ranges::equal_to eq;
    int a = 1, b = 1;
    int* p = &a; int* q = &b;
    std::printf("eq=%d ne=%d ptrs=%d\n",
        (int)eq(a, b), (int)eq(a, 2), (int)eq(p, q));
    return 0;
}
