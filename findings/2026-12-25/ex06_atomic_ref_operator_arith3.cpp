#include <atomic>
#include <iostream>

int main()
{
    unsigned flags = 0b1111;

    {
        std::atomic_ref<unsigned> ref(flags);
        ref &= 0b1010;     // 0b1010
        ref |= 0b0101;     // 0b1111
        ref ^= 0b0110;     // 0b1001
        std::cout << ref.load() << '\n';
    }

    std::cout << flags << '\n';
}
