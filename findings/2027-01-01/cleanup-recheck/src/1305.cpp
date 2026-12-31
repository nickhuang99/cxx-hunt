#include <type_traits>
#include <cstdio>
int main() { std::printf("%zu\n", sizeof(std::make_unsigned_t<float>)); return 0; }
