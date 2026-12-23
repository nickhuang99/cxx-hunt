#include <atomic>
#include <iostream>

int main()
{
    int value = 10;
    std::atomic_ref<int> ref(value);
    int old = ref.fetch_sub(3);
    std::cout << "old: " << old << ", new: " << value << '\n';
    old = ref.fetch_sub(20);
    std::cout << "old: " << old << ", new: " << value << '\n';
}
