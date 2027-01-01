#include <iostream>
#include <thread>

int main()
{
    std::cout << std::boolalpha
              << "default-constructed id == id{}: " << (std::thread::id{} == std::thread::id()) << '\n';

    std::thread::id main_id = std::this_thread::get_id();
    std::thread::id worker_id;

    std::thread t([&worker_id] { worker_id = std::this_thread::get_id(); });
    t.join();

    std::cout << "main id != worker id: " << (main_id != worker_id) << '\n';
    std::cout << "default id != main id: " << (std::thread::id{} != main_id) << '\n';
}
