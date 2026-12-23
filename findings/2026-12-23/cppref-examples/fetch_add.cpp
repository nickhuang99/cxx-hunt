#include <atomic>
#include <iostream>
#include <thread>

int main()
{
    int value = 0;
    std::atomic_ref<int> ref(value);
    std::thread t1([&] { for (int i = 0; i < 1000; ++i) ref.fetch_add(1); });
    std::thread t2([&] { for (int i = 0; i < 1000; ++i) ref.fetch_add(1); });
    t1.join();
    t2.join();
    std::cout << "value: " << value << '\n';
    std::cout << "fetch_add returned: " << ref.fetch_add(5) - 5 << '\n';
    std::cout << "value: " << value << '\n';
}
