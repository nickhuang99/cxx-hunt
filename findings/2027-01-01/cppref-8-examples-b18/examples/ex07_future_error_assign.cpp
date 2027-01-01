#include <cstring>
#include <future>
#include <iostream>

int main()
{
    // std::future_error's constructor is private: get instances from failed operations
    auto make = [](std::future_errc errc) {
        try {
            throw std::future_error(errc);
        } catch (const std::future_error& e) {
            return e;
        }
    };
    std::future_error e1 = make(std::future_errc::no_state);
    std::future_error e2 = make(std::future_errc::broken_promise);

    e1 = e2;                                        // assign contents
    std::cout << std::boolalpha
              << "what() equal after assign: " << (std::strcmp(e1.what(), e2.what()) == 0) << '\n'
              << "code() == broken_promise: " << (e1.code() == std::future_errc::broken_promise) << '\n';
}
