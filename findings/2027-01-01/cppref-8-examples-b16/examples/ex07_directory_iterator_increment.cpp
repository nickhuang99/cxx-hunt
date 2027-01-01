#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

int main()
{
    namespace fs = std::filesystem;
    fs::path dir = fs::temp_directory_path() / "cppref_dir_iter_example";
    fs::remove_all(dir);
    fs::create_directories(dir);
    { std::ofstream(dir / "a.txt"); }        // create two entries deterministically
    { std::ofstream(dir / "b.txt"); }

    fs::directory_iterator it(dir), end;
    std::cout << std::boolalpha << "at end: " << (it == end) << '\n';

    std::error_code ec;
    it.increment(ec);                        // (2) advance to the next entry, error code version
    std::cout << "increment(ec): ec = " << ec.message() << '\n';
    ++it;                                    // (1) operator++: reaches the end here
    std::cout << "after ++it, at end: " << (it == end) << '\n';

    fs::remove_all(dir);
}
