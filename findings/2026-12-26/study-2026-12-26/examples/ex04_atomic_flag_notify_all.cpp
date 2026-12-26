#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>

int main()
{
    std::atomic_flag flag = ATOMIC_FLAG_INIT;
    std::thread waiter([&] {
        flag.wait(false);                      // wait until flag is set
        std::cout << "flag set\n";
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    flag.test_and_set();
    flag.notify_all();
    waiter.join();
}
