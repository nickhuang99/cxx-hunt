#include <chrono>
#include <iostream>
#include <thread>

int main()
{
    {
        std::jthread t([](std::stop_token st) {
            while (!st.stop_requested())
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            std::cout << "worker saw stop request\n";
        });
        // leaving the scope calls ~jthread: request_stop() then join()
    }
    std::cout << "jthread destroyed (stop requested and joined)\n";
}
