// cppreference / w/cpp/error/get_terminate — Example (draft)
// Requirement: C++11 <exception>
// Design purpose: read (and restore) the installed terminate handler; get_terminate lets you save it.
#include <exception>
#include <iostream>

void my_handler()
{
    std::cout << "my terminate handler\n";
    std::abort();
}

int main()
{
    std::terminate_handler old = std::get_terminate();
    std::cout << "handler installed: " << (old != nullptr) << '\n';
    std::set_terminate(my_handler);
    std::cout << "is now my_handler: " << (std::get_terminate() == &my_handler) << '\n';
    std::set_terminate(old);
    std::cout << "restored: " << (std::get_terminate() == old) << '\n';
}
