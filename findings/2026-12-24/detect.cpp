// cppreference cpp/filesystem/read_symlink second Example, updated in revid 192684
// (was 192681: it "assumed" the walk would come back to L0 after 100 hops).
// Now a visited set decides whether a chain is a cycle, and a 50-link chain that ends
// at an ordinary file is shown for contrast.
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_set>

namespace fs = std::filesystem;

int main()
{
    fs::path dir = fs::temp_directory_path() / "symlink_cycle_demo";
    fs::remove_all(dir);
    fs::create_directory(dir);
    // a cycle of 100 links in two lines: L0 -> L1 -> ... -> L99 -> L0
    for (int i = 0; i < 100; ++i)
        fs::create_symlink("L" + std::to_string((i + 1) % 100), dir / ("L" + std::to_string(i)));
    // and a 50-link chain that ends at an ordinary file
    { std::ofstream(dir / "file.txt") << "data\n"; }
    fs::create_symlink("file.txt", dir / "F0");
    for (int i = 1; i < 50; ++i)
        fs::create_symlink("F" + std::to_string(i - 1), dir / ("F" + std::to_string(i)));

    for (const char* name : {"L0", "F49"})
    {
        fs::path p = dir / name;
        std::unordered_set<std::string> seen; // visited links: this detects a cycle
        while (fs::is_symlink(fs::symlink_status(p)))
        {
            if (!seen.insert(p.lexically_normal().string()).second)
                break; // already visited: a cycle
            p = p.parent_path() / fs::read_symlink(p);
        }
        if (fs::is_symlink(fs::symlink_status(p)))
            std::cout << name << ": cycle after " << seen.size() << " links\n";
        else
            std::cout << name << ": resolves to " << p.filename().string()
                      << " after " << seen.size() << " links\n";
    }

    std::error_code ec;
    std::cout << "exists(L0): " << fs::exists(dir / "L0", ec) << " (" << ec.message() << ")\n";

    fs::remove_all(dir); // removes the links themselves, never their targets
}
