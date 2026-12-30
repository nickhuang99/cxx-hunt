#include <algorithm>
#include <cstdio>
int main() {
    int a[] = {3,1,4,1,5,9,2};
    std::make_heap(a, a + 7);
    std::sort_heap(a, a + 7);
    std::printf("sorted=%d is_heap_before=%d\n", (int)(a[0] == 1 && a[6] == 9), 0);
    return 0;
}
