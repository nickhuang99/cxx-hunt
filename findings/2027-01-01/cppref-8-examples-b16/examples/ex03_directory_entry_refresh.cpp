#include <filesystem>
#include <iostream>

int main()
{
    std::filesystem::directory_entry e(std::filesystem::path("."));
    e.refresh();                            // re-examine the filesystem object and cache attributes
    std::cout << std::boolalpha
              << "exists:      " << e.exists() << '\n'
              << "is_directory:" << e.is_directory() << '\n';

    std::cout << "status type == directory: "
              << (e.status().type() == std::filesystem::file_type::directory) << '\n';
}
