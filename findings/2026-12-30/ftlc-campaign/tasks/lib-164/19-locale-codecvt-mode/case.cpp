#include <codecvt>
#include <cstdio>
int main() {
    std::codecvt_mode m = std::little_endian;
    std::codecvt_mode c = static_cast<std::codecvt_mode>(std::consume_header | std::generate_header);
    std::printf("le=%d hdr=%d\n", (int)(m == std::little_endian), (int)(c != std::little_endian));
    return 0;
}
