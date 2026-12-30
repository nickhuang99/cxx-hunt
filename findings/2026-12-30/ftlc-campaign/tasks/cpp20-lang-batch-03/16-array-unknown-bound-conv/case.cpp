#include <cstdio>
#include <type_traits>
// P0388R4 permit conversions to arrays of unknown bound
int arr3[3] = {10, 20, 30};
int (&u1)[] = arr3;                 // array of unknown bound reference binding
int (*p1)[] = &arr3;                // pointer to unknown bound array
int& first_elem(int (&a)[]) { return a[0]; }
int main() {
    u1[1] = 21;
    int arr2[2][3] = {{1,2,3},{4,5,6}};
    int (&m)[][3] = arr2;
    std::printf("%d %d %d %d %d\n", u1[1], (*p1)[2], m[1][0],
                std::is_same_v<decltype(u1), int(&)[]>, first_elem(arr3));
    return 0;
}
