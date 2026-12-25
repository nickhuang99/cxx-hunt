#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

int main()
{
    std::cout << std::boolalpha;

    fs::path p = "/usr/include/c++/11/vector";
    fs::path q = "/usr/include/c++/11/array";

    std::cout << (p == q) << '\n'
              << (p < q) << '\n'
              << (q < p) << '\n';
}
