// Minimal repro for the DIFF: after P2493R0 __cpp_concepts must be >= 202002L.
#include <cstdio>
#if __cpp_concepts < 202002L
#error "__cpp_concepts is below the P2493R0 value 202002L"
#endif
int main() { std::printf("cpp_concepts=%ld\n", (long)__cpp_concepts); return 0; }
