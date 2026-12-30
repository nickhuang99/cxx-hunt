#include <memory>
int main() { alignas(64) char b[64]{}; return std::is_sufficiently_aligned<64>((void*)b) ? 0 : 1; }
