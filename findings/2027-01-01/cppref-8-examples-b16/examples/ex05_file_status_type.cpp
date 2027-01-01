#include <filesystem>
#include <iostream>

int main()
{
    std::filesystem::file_status s;

    s.type(std::filesystem::file_type::character);     // (2) setter
    std::cout << std::boolalpha << "type is character: "
              << (s.type() == std::filesystem::file_type::character) << '\n';   // (1) getter

    s.type(std::filesystem::file_type::fifo);
    std::cout << "type is fifo: " << (s.type() == std::filesystem::file_type::fifo) << '\n';
}
