#include <filesystem>
#include <fstream>
#include <iostream>

int main()
{
    namespace fs = std::filesystem;
    fs::create_directories("rdi_pop_demo/sub");
    std::ofstream("rdi_pop_demo/sub/b.txt") << "b";

    auto it = fs::recursive_directory_iterator("rdi_pop_demo");
    const fs::recursive_directory_iterator end;

    std::cout << "depth " << it.depth() << ": " << it->path().filename().string() << '\n';
    ++it;                                  // step into the directory -> depth 1
    std::cout << "depth " << it.depth() << ": " << it->path().filename().string() << '\n';
    it.pop();                              // move one level up: children of sub are skipped
    std::cout << std::boolalpha << "after pop() == end: " << (it == end) << '\n';

    fs::remove_all("rdi_pop_demo");
}
