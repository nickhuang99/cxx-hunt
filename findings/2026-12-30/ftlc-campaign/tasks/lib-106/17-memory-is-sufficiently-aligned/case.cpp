#include <memory>
#include <cstdio>
int main(){ alignas(16) char c[16]; std::printf("%d %d\n", (int)std::is_sufficiently_aligned<8>(c), (int)std::is_sufficiently_aligned<32>(c)); }
