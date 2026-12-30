// probe: random_device(token) is implementation-defined ([rand.device]/2)
#include <random>
#include <cstdio>
#include <exception>
int main() {
    try {
        std::random_device bad("definitely_not_a_token");
        unsigned v = bad();
        std::printf("bad-token-threw=0 v_le_max=%d\n", v <= std::random_device::max());
    } catch (const std::exception& e) {
        std::printf("bad-token-threw=1\n");
    }
    return 0;
}
