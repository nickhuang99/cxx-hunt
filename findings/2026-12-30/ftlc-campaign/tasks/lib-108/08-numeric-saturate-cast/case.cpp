#include <numeric>
#include <cstdint>
#include <cstdio>
int main(){ std::printf("%d %d\n", (int)std::saturate_cast<std::int8_t>(696), (int)std::saturate_cast<std::uint8_t>(-5)); }
