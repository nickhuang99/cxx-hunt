#include <exception>
#include <future>
#include <iostream>
#include <thread>

int main()
{
    std::promise<int> p;
    auto f = p.get_future();

    std::thread t([&p] {
        p.set_exception_at_thread_exit(std::make_exception_ptr(std::runtime_error("boom")));
        std::cout << "thread about to exit (state not ready yet)\n";
    });
    t.join();                                     // state becomes ready when the thread exits

    try {
        (void)f.get();
    } catch (const std::exception& e) {
        std::cout << "future.get() threw: " << e.what() << '\n';
    }
}
