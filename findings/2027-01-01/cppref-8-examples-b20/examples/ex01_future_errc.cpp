#include <future>
#include <iostream>

int main()
{
    // future_errc is an enum class with 4 required values; each converts to error_code
    std::error_code ec = std::make_error_code(std::future_errc::broken_promise);
    std::cout << "broken_promise -> \"" << ec.message() << "\"\n"
              << std::boolalpha << "value non-zero: " << (ec.value() != 0) << '\n'
              << "category name: " << ec.category().name() << '\n';

    // all error codes are distinct
    std::cout << "no_state != broken_promise: "
              << (ec != std::make_error_code(std::future_errc::no_state)) << '\n';
}
