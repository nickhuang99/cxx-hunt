#include <future>
#include <iostream>
#include <string>

int main()
{
    try {
        std::promise<int> p;
        std::future<int> f = p.get_future();
        p.get_future();                 // second get_future -> future_error
    } catch (const std::future_error& e) {
        std::cout << "caught future_error: " << e.what()
                  << " (code: " << e.code().message() << ")\n";
        std::future_error copy = e;     // (1) copy constructor
        std::cout << "copy.what() == e.what(): " << std::boolalpha
                  << (std::string(copy.what()) == e.what()) << '\n';
    }

    std::future_error made(std::future_errc::broken_promise);   // (2) C++17
    std::cout << "made: " << made.code().message() << '\n';
}
