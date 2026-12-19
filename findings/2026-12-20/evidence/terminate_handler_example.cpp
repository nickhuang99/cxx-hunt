// cppreference / w/cpp/error/terminate_handler — Example (draft)
// Requirement: C++11 <exception>
// Design purpose: std::terminate_handler is the function-pointer type installed by std::set_terminate
// and queried by std::get_terminate; it must not return.
#include <exception>
#include <iostream>
#include <cstdlib>

void on_terminate()
{
    std::cout << "terminate_handler called\n";
    std::abort();
}

int main()
{
    std::terminate_handler h = &on_terminate;
    std::set_terminate(h);
    std::cout << "installed as expected: " << (std::get_terminate() == h) << '\n';
}
