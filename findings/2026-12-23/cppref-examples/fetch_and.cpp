#include <atomic>
#include <iostream>

int main()
{
    unsigned value = 0b1010;
    std::atomic_ref<unsigned> ref(value);
    unsigned old = ref.fetch_and(0b0110);
    std::cout << "old: " << old << ", new: " << value << '\n';
}
