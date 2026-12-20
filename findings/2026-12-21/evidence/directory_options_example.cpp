// cppreference / w/cpp/filesystem/directory_options — Example (draft)
// Requirement: C++17 <filesystem>
// Design purpose: bitmask enum that controls how directory_iterator / recursive_directory_iterator walk a tree.
#include <filesystem>
#include <fstream>
#include <iostream>

namespace fs = std::filesystem;

int main()
{
    fs::path dir = fs::temp_directory_path() / "cppref_dir_options_demo";
    fs::create_directories(dir);
    { std::ofstream(dir / "a.txt") << "a\n"; }
    std::error_code ec;
    fs::directory_iterator it(dir, fs::directory_options::skip_permission_denied, ec);
    for (const auto& e : it)
        std::cout << e.path().filename().string() << '\n';
    std::cout << "options is bitmask: "
              << ((fs::directory_options::skip_permission_denied | fs::directory_options::follow_directory_symlink) != fs::directory_options::none) << '\n';
    fs::remove_all(dir);
}
