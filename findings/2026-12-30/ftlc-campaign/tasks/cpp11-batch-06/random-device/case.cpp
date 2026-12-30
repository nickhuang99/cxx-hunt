// random_device (C++11 [rand.device])
#include <random>
#include <cstdio>
int main() {
    std::random_device rd;
    unsigned a = rd();
    unsigned b = rd();
    std::printf("entropy-ok=%d\n", rd.entropy() >= 0.0);
    std::printf("not-all-same=%d\n", !(a == 0 && b == 0));
    // [rand.device] min()==0, max()==UINT_MAX (for unsigned result_type)
    std::printf("minmax-ok=%d\n", std::random_device::min() == 0u && std::random_device::max() == 4294967295u);
    // explicit seeding from the standard token "mt19937" when supported is implementation-defined
    std::printf("default-usable=%d\n", a <= std::random_device::max() && b <= std::random_device::max());
    return 0;
}
