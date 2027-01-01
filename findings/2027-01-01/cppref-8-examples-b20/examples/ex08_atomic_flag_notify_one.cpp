#include <atomic>
#include <iostream>
#include <thread>

int main()
{
    std::atomic_flag f = ATOMIC_FLAG_INIT;

    std::thread t([&f] {
        std::atomic_flag_wait(&f, false);  // blocks while f.test() == false
        std::cout << "waiter woke up\n";
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    f.test_and_set();                      // change the value the waiter is waiting on
    std::atomic_flag_notify_one(&f);       // unblock at least one waiter
    t.join();

    std::cout << std::boolalpha << "flag.test() == true: " << f.test() << '\n';
}
