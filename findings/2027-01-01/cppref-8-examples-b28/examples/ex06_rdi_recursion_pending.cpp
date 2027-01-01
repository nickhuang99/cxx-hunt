#include <filesystem>
#include <iostream>

int main()
{
    std::error_code ec;
    std::filesystem::recursive_directory_iterator it("/tmp", ec);
    if (it == std::filesystem::recursive_directory_iterator())
        return 0;

    std::cout << std::boolalpha << "pending at start: " << it.recursion_pending() << '\n';
    it.disable_recursion_pending();           // do not descend into this directory
    std::cout << "pending after disable: " << it.recursion_pending() << '\n';
}
