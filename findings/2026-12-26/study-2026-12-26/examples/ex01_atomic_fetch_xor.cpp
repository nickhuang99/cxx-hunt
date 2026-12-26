#include <atomic>
#include <iostream>

int main()
{
    std::atomic<unsigned> x{0b1100};
    std::cout << std::hex << x.load() << '\n';
    unsigned prev = std::atomic_fetch_xor(&x, 0b1010u);
    std::cout << "prev=" << prev << " now=" << x.load() << '\n';
}
