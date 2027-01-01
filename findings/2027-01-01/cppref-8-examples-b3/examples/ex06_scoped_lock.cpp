#include <iostream>
#include <mutex>
#include <thread>

int main()
{
    std::mutex m1, m2;
    int a = 0, b = 0;

    std::thread t([&] {
        for (int i = 0; i < 1000; ++i) {
            std::scoped_lock lock(m1, m2);  // deadlock-avoiding std::lock(m1, m2)
            ++a;
            ++b;
        }
    });

    for (int i = 0; i < 1000; ++i) {
        std::scoped_lock lock(m1, m2);
        ++a;
        ++b;
    }
    t.join();
    std::cout << "a=" << a << " b=" << b << '\n';
}
