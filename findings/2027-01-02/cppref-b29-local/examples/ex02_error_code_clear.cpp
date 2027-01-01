#include <system_error>
#include <iostream>

int main()
{
    std::error_code ec = std::make_error_code(std::errc::timed_out);
    std::cout << "before clear: " << ec.message() << '\n';
    ec.clear();
    std::cout << "after clear: bool(ec)=" << static_cast<bool>(ec) << '\n';
}
