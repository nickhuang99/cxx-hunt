#include <filesystem>
#include <iostream>
#include <system_error>

int main()
{
    std::error_code ec = std::make_error_code(std::errc::no_such_file_or_directory);

    // constructor (1): what_arg + error_code
    std::filesystem::filesystem_error e("open failed", ec);
    std::cout << e.what() << '\n'
              << "code == no_such_file_or_directory: "
              << (e.code() == std::errc::no_such_file_or_directory) << '\n';

    // constructor (3): what_arg + path1 + error_code
    std::filesystem::filesystem_error e2("open failed", "a.txt", ec);
    std::cout << "path1 = " << e2.path1().string() << '\n';
}
