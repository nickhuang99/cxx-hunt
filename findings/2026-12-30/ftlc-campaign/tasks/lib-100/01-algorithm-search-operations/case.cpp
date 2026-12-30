#include <algorithm>
#include <cstdio>
int main() {
    int a[] = {1,3,5,7};
    std::printf("all=%d any=%d none=%d\n", (int)std::all_of(a, a + 4, [](int x){ return x > 0; }), (int)std::any_of(a, a + 4, [](int x){ return x == 5; }), (int)std::none_of(a, a + 4, [](int x){ return x < 0; }));
    return 0;
}
