#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main()
{
    namespace fs = std::filesystem;
    fs::create_directories("rdi_demo/sub");
    std::ofstream("rdi_demo/a.txt") << "a";
    std::ofstream("rdi_demo/sub/b.txt") << "b";

    std::vector<std::string> seen;
    for (auto it = fs::recursive_directory_iterator("rdi_demo");
         it != fs::recursive_directory_iterator(); ++it) {
        seen.push_back(std::to_string(it.depth()) + " " + it->path().filename().string()
                       + " recursion_pending=" + std::to_string(it.recursion_pending()));
        if (it->is_directory())
            it.disable_recursion_pending();   // ++ will not iterate into this directory
    }
    std::sort(seen.begin(), seen.end());      // directory order is unspecified
    for (const auto& s : seen)
        std::cout << s << '\n';
    fs::remove_all("rdi_demo");
}
