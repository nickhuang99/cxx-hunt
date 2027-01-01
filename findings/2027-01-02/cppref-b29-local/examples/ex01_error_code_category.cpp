#include <system_error>
#include <iostream>

int main()
{
    const std::error_code ec = std::make_error_code(std::errc::invalid_argument);
    std::cout << "category: " << ec.category().name() << '\n';
    std::cout << "value: " << ec.value() << '\n';
}
