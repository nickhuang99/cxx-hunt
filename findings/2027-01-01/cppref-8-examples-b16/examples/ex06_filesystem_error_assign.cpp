#include <cstring>
#include <filesystem>
#include <iostream>
#include <system_error>

int main()
{
    std::error_code ec = std::make_error_code(std::errc::no_such_file_or_directory);
    std::filesystem::filesystem_error e1("a", ec);
    std::filesystem::filesystem_error e2("b", ec);

    e1 = e2;                                // assign contents
    std::cout << std::boolalpha
              << "what() equal after assign: " << (std::strcmp(e1.what(), e2.what()) == 0) << '\n'
              << "code(): " << e1.code().message() << '\n';
}
