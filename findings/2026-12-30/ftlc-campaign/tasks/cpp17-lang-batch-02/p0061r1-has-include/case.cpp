// P0061R1: __has_include in preprocessor conditionals (C++17)
// Tests the operator in #if / #elif with <header>, "header", computed macro and
// the two-operand form __has_include(...) in a macro expansion.
#include <cstdio>

#ifndef __has_include
#error "P0061R1: __has_include is required in C++17"
#endif

#if __has_include(<cstdio>)
#define HAS_CSTDIO 1
#else
#define HAS_CSTDIO 0
#endif

#if __has_include("definitely_missing_header_xyz.h")
#define HAS_MISSING 1
#else
#define HAS_MISSING 0
#endif

#define NC <cstddef>
#if __has_include(NC)
#define HAS_MACRO_HDR 1
#else
#define HAS_MACRO_HDR 0
#endif

#if __has_include(<cstdio>) && !__has_include("nope_nope.h")
#define COMBO 1
#elif __has_include("nope_nope.h")
#define COMBO 2
#else
#define COMBO 3
#endif

int main() {
    std::printf("cstdio=%d missing=%d macro_hdr=%d combo=%d\n",
                HAS_CSTDIO, HAS_MISSING, HAS_MACRO_HDR, COMBO);
    return 0;
}
