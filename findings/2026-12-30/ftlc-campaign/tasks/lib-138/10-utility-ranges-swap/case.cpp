#include <concepts>
#include <utility>
#include <cstdio>
int main() {
    int x = 1, y = 2;
    std::ranges::swap(x, y);
    int arr[2] = {3, 4}, brr[2] = {5, 6};
    std::ranges::swap(arr, brr);
    std::printf("x=%d y=%d a0=%d b0=%d\n", x, y, arr[0], brr[0]);
    return 0;
}
