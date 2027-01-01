#include <filesystem>
#include <iostream>

int main()
{
    // (1) default: file_type::none
    std::filesystem::file_status s0;
    std::cout << std::boolalpha << "default type == none: "
              << (s0.type() == std::filesystem::file_type::none) << '\n';

    // (4) from type + permissions
    std::filesystem::file_status s1(std::filesystem::file_type::regular,
                                    std::filesystem::perms::owner_read | std::filesystem::perms::owner_write);
    std::cout << "s1 type == regular: " << (s1.type() == std::filesystem::file_type::regular) << '\n'
              << "s1 has owner_read:  "
              << ((s1.permissions() & std::filesystem::perms::owner_read) != std::filesystem::perms::none) << '\n';
}
