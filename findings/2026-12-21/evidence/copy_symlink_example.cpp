// cppreference / w/cpp/filesystem/copy_symlink — Example (draft)
// Requirement: C++17 <filesystem>
// Design purpose: copy a symbolic link (not its target) to a new path.
#include <filesystem>
#include <fstream>
#include <iostream>

namespace fs = std::filesystem;

int main()
{
    fs::path dir = fs::temp_directory_path() / "cppref_copy_symlink_demo";
    fs::create_directories(dir);
    fs::path target = dir / "target.txt";
    { std::ofstream(target) << "hello\n"; }
    fs::path link = dir / "link.txt";
    fs::create_symlink(target, link);
    fs::path link2 = dir / "link2.txt";
    fs::copy_symlink(link, link2);
    std::cout << "is_symlink(link2): " << fs::is_symlink(link2) << '\n';
    std::cout << "target of link2: " << fs::read_symlink(link2).filename().string() << '\n';
    fs::remove_all(dir);
}
