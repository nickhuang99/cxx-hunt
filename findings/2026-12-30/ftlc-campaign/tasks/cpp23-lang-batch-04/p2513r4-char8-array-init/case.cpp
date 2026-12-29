// P2513R4: char8_t compatibility and portability fix (DR against C++20)
// A UTF-8 string literal may initialize an array of char or unsigned char.
#include <cstdio>
#include <cstring>
#include <cstddef>

char a[] = u8"abc";
unsigned char b[] = u8"xyz";
char c[6] = u8"hi";               // zero-filled tail
char8_t d[] = u8"q";              // unchanged: char8_t array
int main() {
    std::printf("a=%zu cmp=%d tail=%d b=%zu b2=%d c=%zu c5=%d d=%zu\n",
                sizeof(a), (int)std::strcmp(a, "abc"), (int)a[3],
                sizeof(b), (int)b[2], sizeof(c), (int)c[5], sizeof(d));
    return 0;
}
