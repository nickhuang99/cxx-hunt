#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>

int main()
{
    std::atomic_flag f = ATOMIC_FLAG_INIT;
    f.test_and_set();                      // start in the "true" state the waiter waits on

    std::thread t([&f] {
        // loop: atomic_flag_wait returns when f.test() != true (or spuriously)
        while (f.test(std::memory_order_seq_cst))
            std::atomic_flag_wait(&f, true);
        std::cout << "waiter saw flag cleared\n";
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    f.clear();                             // change the value the waiter is waiting on
    std::atomic_flag_notify_one(&f);       // wake the waiter
    t.join();

    std::cout << std::boolalpha << "flag.test() == false: " << !f.test() << '\n';
}
