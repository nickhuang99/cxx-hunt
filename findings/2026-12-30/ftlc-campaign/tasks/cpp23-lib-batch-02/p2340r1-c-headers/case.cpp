// P2340R1: Clarifying the status of the "C headers"
// C++ headers <c...> declare in std:: (and may also in global); C headers <...h> are valid too.
#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <cinttypes>
#include <stdint.h>
#include <string.h>

int main() {
    std::int32_t i32 = INT32_C(7);
    std::uint64_t u = UINT64_MAX;           // C macro usable unqualified
    int32_t g32 = 3;                        // C header global name
    const char* s = "hello";
    std::size_t n = std::strlen(s);
    std::size_t n2 = ::strlen(s);
    std::printf("alpha=%d len=%zu len2=%zu i32=%d g32=%d ubig=%d sz=%zu abs=%d atoi=%d\n",
                (int)(std::isalpha('a') != 0), n, n2, (int)i32, (int)g32,
                (int)(u > 0), sizeof(std::size_t), std::abs(-3), std::atoi("41"));
    return 0;
}
