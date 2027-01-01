#include <iostream>
#include <sstream>
#include <syncstream>

int main()
{
    std::stringbuf target;
    std::syncbuf out(&target);
    std::cout << std::boolalpha
              << "get_wrapped() == &target: " << (out.get_wrapped() == &target) << '\n'
              << "get_wrapped() == nullptr: " << (out.get_wrapped() == nullptr) << '\n';
}
