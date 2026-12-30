#include <cstdint>
#include <cstdio>
int main() {
    std::printf("int8=%d int32=%d int64=%d\n", (int)sizeof(std::int8_t), (int)sizeof(std::int32_t), (int)sizeof(std::int64_t));
    return 0;
}
