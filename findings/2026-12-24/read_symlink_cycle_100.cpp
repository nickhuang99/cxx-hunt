// draft for cppreference cpp/filesystem/read_symlink second Example (committed revid 192681)
// 29 lines total: 8 of them build the cycle by a single for loop; the rest walk it by hand.
#include <filesystem>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

int main()
{
    fs::path dir = fs::temp_directory_path() / "symlink_cycle_demo";
    fs::remove_all(dir);
    fs::create_directory(dir);
    // a cycle of 100 links in two lines: L0 -> L1 -> ... -> L99 -> L0
    for (int i = 0; i < 100; ++i)
        fs::create_symlink("L" + std::to_string((i + 1) % 100), dir / ("L" + std::to_string(i)));

    std::error_code ec;
    std::cout << "exists(L0): " << fs::exists(dir / "L0", ec) << " (" << ec.message() << ")\n";

    fs::path p = dir / "L0";
    int hops = 0;
    do
        p = p.parent_path() / fs::read_symlink(p);
    while (p.filename() != "L0" && ++hops < 100);
    std::cout << "cycle length: " << hops + 1 << " links\n";

    fs::remove_all(dir); // removes the links themselves, never their targets
}
