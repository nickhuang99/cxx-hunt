#include <system_error>
#include <iostream>

int main()
{
    std::error_code ec = std::make_error_code(std::errc::file_exists);
    std::cout << "value: " << ec.value() << '\n';
    std::cout << "is EEXIST: " << (ec == std::errc::file_exists) << '\n';
}
