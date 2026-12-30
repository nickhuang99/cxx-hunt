// N3472 — Binary literals (0b / 0B prefix), C++14.
#include <cstdio>
#include <cstdint>
constexpr int kBits = 0b1010;
static_assert(0b1111 == 15, "binary literal");
static_assert(0B10000000 == 128, "uppercase 0B");
int main() {
    int a = 0b0;
    int b = 0b1010;
    unsigned u = 0b11111111u;
    long l = 0B10000000000L;
    unsigned long long ull = 0b11110000111100001111000011110000ULL;
    std::uint8_t byte = 0b01010101;
    int arr[0b11] = {0b1, 0b10, 0b11};
    int sw = 0;
    switch (b) { case 0b1010: sw = 1; break; default: sw = 0; }
    int sum = 0; for (int i = 0; i < 0b11; ++i) sum += arr[i];
    std::printf("a=%d b=%d u=%u l=%ld ull=%llu byte=%d sw=%d sum=%d\n",
                a, b, u, l, ull, (int)byte, sw, sum);
    return 0;
}
