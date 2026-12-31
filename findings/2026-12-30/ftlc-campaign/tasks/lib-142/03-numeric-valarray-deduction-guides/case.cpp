#include <valarray>
#include <cstdio>
int main() {
    int arr[3] = {1, 2, 3};
    std::valarray v(arr, 3);
    std::printf("size=%d sum=%d\n", (int)v.size(), (int)v.sum());
    return 0;
}
