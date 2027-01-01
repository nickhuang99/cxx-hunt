#include <iostream>
#include <latch>
#include <thread>

int main()
{
    std::latch ready(1);
    int value = 0;

    std::thread t([&] {
        value = 42;
        ready.count_down();  // counter 1 -> 0
    });

    ready.wait();  // blocks until the counter reaches 0
    std::cout << "value = " << value << '\n';
    t.join();
}
