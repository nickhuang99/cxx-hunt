#include <atomic>
#include <iostream>

int main()
{
    int value = 5;
    std::atomic_ref<int> ref(value);
    const int prev = ref.fetch_max(9);   // atomic max on the referenced object
    std::cout << "prev = " << prev << ", value = " << value << '\n';   // 5, 9
    const int prev2 = ref.fetch_min(4);
    std::cout << "prev = " << prev2 << ", value = " << value << '\n';  // 9, 4
}
