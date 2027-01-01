#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>

int main()
{
    std::atomic_flag f = ATOMIC_FLAG_INIT;  // clear: test() == false

    std::thread t([&f] {
        while (!f.test(std::memory_order_seq_cst))
            std::atomic_flag_wait(&f, false);     // blocks while test() == old
        std::cout << "waiter woke up\n";
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    f.test_and_set();                      // change the value the waiter waits on
    std::atomic_flag_notify_one(&f);       // unblock at least one waiter
    t.join();

    std::cout << std::boolalpha << "flag.test() == true: " << f.test() << '\n';
}
