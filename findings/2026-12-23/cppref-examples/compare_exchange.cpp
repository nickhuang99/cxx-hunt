#include <atomic>
#include <iostream>

int main()
{
    int value = 10;
    std::atomic_ref<int> ref(value);
    int expected = 10;
    bool ok = ref.compare_exchange_strong(expected, 20);
    std::cout << "first:  ok=" << ok << " expected=" << expected << " value=" << value << '\n';
    expected = 10;
    ok = ref.compare_exchange_weak(expected, 30);
    std::cout << "second: ok=" << ok << " expected=" << expected << " value=" << value << '\n';
}
