#include <iostream>
#include <latch>
#include <thread>

int main()
{
    std::latch start(2);   // two participants: main + worker

    std::thread t([&] {
        std::cout << "worker arrives\n";
        start.arrive_and_wait();  // count_down() then wait()
        std::cout << "worker proceeds\n";
    });

    std::cout << "main arrives\n";
    start.arrive_and_wait();      // both arrivals -> counter 0 -> both proceed
    t.join();
    std::cout << "main done\n";
}
