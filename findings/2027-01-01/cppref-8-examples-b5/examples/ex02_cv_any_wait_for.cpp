#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <thread>

using namespace std::chrono_literals;

int main()
{
    std::mutex m;
    std::condition_variable_any cv;
    bool ready = false;

    std::thread t([&] {
        std::this_thread::sleep_for(50ms);
        {
            std::lock_guard lock(m);
            ready = true;
        }
        cv.notify_one();
    });

    std::unique_lock lock(m);
    bool ok = cv.wait_for(lock, 5s, [&] { return ready; });
    std::cout << std::boolalpha << "condition_variable_any wait_for predicate = " << ok << '\n';

    lock.unlock();
    t.join();
}
