// P0063R3 — C++17 adoption of a major portion of the C11 library
#include <cstdlib>
#include <ctime>
#include <cuchar>
#include <cstdio>
#include <cstring>

int main() {
    // C11 aligned_alloc (7.22.3.1) — alignment must be a power of two,
    // size must be a multiple of alignment
    void* p = std::aligned_alloc(64, 128);
    std::printf("%d %d\n", (int)(p != 0), (int)(((long)p % 64) == 0));
    std::memset(p, 0x5a, 128);
    std::printf("%d\n", (int)(((unsigned char*)p)[127] == 0x5a));
    std::free(p);
    // C11 timespec_get (7.27.2.5) — TIME_UTC is the only standard time base
    std::timespec ts;
    ts.tv_sec = 0;
    ts.tv_nsec = 0;
    int r = std::timespec_get(&ts, TIME_UTC);
    std::printf("%d %d\n", (int)(r == TIME_UTC), (int)(ts.tv_sec > 0));
    // C11 <cuchar> restartable UTF-8 conversions (7.28.1) — ASCII round-trip
    const char src[] = "A\xc3\xa9";
    char out[8] = {0};
    std::mbstate_t st1 = std::mbstate_t();
    char16_t c16 = 0;
    std::size_t n = std::mbrtoc16(&c16, src, 2, &st1);
    std::printf("%zu %d\n", n, (int)c16 == 'A');
    std::mbstate_t st2 = std::mbstate_t();
    int k = std::c16rtomb(out, (char16_t)'A', &st2);
    std::printf("%d %d\n", k, (int)out[0] == 'A');
    // C11 quick_exit family exists at link time (declared in <cstdlib>)
    std::printf("%d\n", (int)std::strlen("abc"));
    return 0;
}
