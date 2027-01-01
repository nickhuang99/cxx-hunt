#include <filesystem>
#include <fstream>
#include <iostream>
#include <system_error>

int main()
{
    namespace fs = std::filesystem;
    fs::path dir = fs::temp_directory_path() / "cppref_dir_iter_ctor_example";
    fs::remove_all(dir);
    fs::create_directories(dir);
    { std::ofstream(dir / "a.txt"); }

    // (1) default: the end iterator
    fs::directory_iterator end;
    std::cout << std::boolalpha << "default is end: " << (end == fs::directory_iterator{}) << '\n';

    // (2)/(4) from a path: (4) is non-throwing and reports errors via ec
    std::error_code ec;
    fs::directory_iterator it(dir, ec);
    std::cout << "constructed dir, ec clear: " << (ec == std::error_code{}) << '\n'
              << "at end: " << (it == end) << '\n';

    fs::directory_iterator bad("/no/such/dir/xyz", ec);
    std::cout << "bad path -> ec set: " << bool(ec) << ", equals end: " << (bad == end) << '\n';

    fs::remove_all(dir);
}
