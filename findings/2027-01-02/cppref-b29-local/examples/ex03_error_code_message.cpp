#include <system_error>
#include <iostream>

int main()
{
    std::error_code ec = std::make_error_code(std::errc::permission_denied);
    std::cout << ec.value() << ": " << ec.message() << '\n';
}
