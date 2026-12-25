#include <filesystem>
#include <fstream>
#include <iostream>

namespace fs = std::filesystem;

int main()
{
    const fs::path dir = fs::temp_directory_path() / "hard_link_demo";
    fs::remove_all(dir);
    fs::create_directory(dir);

    const fs::path file = dir / "a.txt";
    { std::ofstream(file) << "x"; }

    fs::create_hard_link(file, dir / "b.txt");
    fs::directory_entry entry{file};
    std::cout << entry.hard_link_count() << '\n';

    fs::remove_all(dir);
}
