// cppreference / w/cpp/error/make_exception_ptr — Example (draft)
// Requirement: C++11 <exception>
// Design purpose: turn an exception object into std::exception_ptr so it can be stored and rethrown later.
#include <exception>
#include <iostream>
#include <string>

int main()
{
    std::exception_ptr ep = std::make_exception_ptr(std::runtime_error("stored error"));
    try {
        std::rethrow_exception(ep);
    } catch (const std::exception& e) {
        std::cout << "caught: " << e.what() << '\n';
    }
    std::cout << "re-throwable: " << (ep ? "yes" : "no") << '\n';
}
