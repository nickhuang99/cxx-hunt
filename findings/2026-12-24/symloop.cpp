#include <filesystem>
#include <fstream>
#include <iostream>
namespace fs = std::filesystem;
int main()
{
    fs::path root = fs::temp_directory_path() / "symloop_demo";
    fs::remove_all(root);
    fs::create_directories(root / "d");
    fs::create_directory_symlink(root / "d", root / "d" / "loop");  // cycle
    int n=0; std::error_code ec;
    try {
        for (auto it = fs::recursive_directory_iterator(root, fs::directory_options::follow_directory_symlink, ec);
             it != fs::recursive_directory_iterator() && n < 200; it.increment(ec)) {
            ++n;
            if (n < 12) std::cout << "  " << it->path().lexically_relative(root).generic_string() << "\n";
        }
        std::cout << "entries visited (cap 200): " << n << " ec=" << ec.message() << "\n";
    } catch (const std::exception& e) {
        std::cout << "exception after " << n << ": " << e.what() << "\n";
    }
    fs::remove_all(root);
}
