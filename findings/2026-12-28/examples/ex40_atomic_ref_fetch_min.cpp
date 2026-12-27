#include <atomic>
#include <iostream>

int main()
{
    int value = 9;
    std::atomic_ref<int> ref(value);
    const int prev = ref.fetch_min(4);
    std::cout << "prev = " << prev << ", value = " << value << '\n';   // 9, 4
}
