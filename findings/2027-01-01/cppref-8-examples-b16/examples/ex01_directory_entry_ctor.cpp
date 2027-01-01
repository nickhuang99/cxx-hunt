#include <filesystem>
#include <iostream>
#include <system_error>

int main()
{
    std::filesystem::path p = ".";

    // (1) default constructor: an empty path
    std::filesystem::directory_entry d0;
    std::cout << "default path empty: " << std::boolalpha << d0.path().empty() << '\n';

    // (4) construct from a path
    std::filesystem::directory_entry d1(p);
    std::cout << "d1.path() == '.': " << (d1.path() == p) << '\n';

    // (5) non-throwing version reports errors via ec
    std::error_code ec;
    std::filesystem::directory_entry bad(std::filesystem::path("/no/such/path/xyz"), ec);
    std::cout << "bad path, ec set: " << (ec != std::errc{}) << ", path: '" << bad.path().string() << "'\n";
}
