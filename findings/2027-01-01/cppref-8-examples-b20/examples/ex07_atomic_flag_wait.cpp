#include <atomic>
#include <iostream>
#include <thread>

int main()
{
    std::atomic_flag f = ATOMIC_FLAG_INIT;

    std::thread t([&f] {
        std::atomic_flag_wait(&f, true);   // blocks while f.test() == true
        std::cout << "waiter unblocked\n";
    });

    // let the waiter go: clear the flag and notify
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    f.clear();
    std::atomic_flag_notify_one(&f);
    t.join();

    std::cout << std::boolalpha << "flag.test() == false: " << !f.test() << '\n';
}
