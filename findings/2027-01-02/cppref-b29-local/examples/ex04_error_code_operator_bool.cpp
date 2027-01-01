#include <system_error>
#include <iostream>

int main()
{
    std::error_code ok;
    std::error_code bad = std::make_error_code(std::errc::no_such_file_or_directory);
    std::cout << std::boolalpha << "ok: " << static_cast<bool>(ok) << '\n'
              << "bad: " << static_cast<bool>(bad) << '\n';
}
