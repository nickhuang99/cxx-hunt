#include <exception>
#include <iostream>
#include <string_view>

int main()
{
    std::exception a;
    std::exception b;
    b = a;                                  // copy assignment
    std::cout << "strcmp(what(), other.what()) == 0: "
              << std::boolalpha << (std::string_view(a.what()) == std::string_view(b.what())) << '\n';

    struct my_error : std::exception
    {
        const char* what() const noexcept override { return "my_error"; }
    } custom;
    a = custom;                             // dynamic types differ: what() copied from the base part
    std::cout << "after assigning custom: " << a.what() << '\n';
}
