#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>
namespace fs = std::filesystem;

int main()
{
    // 1) Order test: create real first then link, and check order; also reverse creation
    {
        fs::path root = fs::temp_directory_path() / "symorder_1";
        fs::remove_all(root);
        fs::create_directories(root / "real" / "sub");
        fs::create_directory_symlink(root / "real", root / "link");
        std::cout << "[1] created real then link; listing order: ";
        for (auto& e : fs::directory_iterator(root)) std::cout << e.path().filename().string() << " ";
        std::cout << "\n";
    }
    {
        fs::path root = fs::temp_directory_path() / "symorder_2";
        fs::remove_all(root);
        fs::create_directories(root / "aaa" / "sub");
        fs::create_directory_symlink(root / "aaa", root / "zzz");
        std::cout << "[2] real=aaa symlink=zzz (symlink lexicographically LAST); order: ";
        for (auto& e : fs::directory_iterator(root)) std::cout << e.path().filename().string() << " ";
        std::cout << "\n";
    }
    {
        // 3) Delete the real directory first, then check the symlink
        fs::path root = fs::temp_directory_path() / "symorder_3";
        fs::remove_all(root);
        fs::create_directories(root / "real" / "sub");
        std::ofstream(root / "real" / "sub" / "f.txt") << "x";
        fs::create_directory_symlink(root / "real", root / "link");
        fs::remove_all(root / "real");               // delete the real tree first
        std::cout << "[3] after removing real: is_symlink(link)=" << fs::is_symlink(root/"link")
                  << " exists(link)=" << fs::exists(root/"link")
                  << " exists(symlink_status)=" << fs::exists(fs::symlink_status(root/"link")) << "\n";
        // iterate with follow_directory_symlink on a dangling symlink
        std::error_code ec;
        int n=0;
        for (auto it = fs::recursive_directory_iterator(root, fs::directory_options::follow_directory_symlink, ec);
             it != fs::recursive_directory_iterator(); it.increment(ec)) { ++n; }
        std::cout << "[3] iterate with follow on dangling link: entries=" << n << " ec=" << ec.message() << "\n";
        // remove the dangling link with remove_all / remove
        std::cout << "[3] remove(link)=" << fs::remove(root/"link") << " exists(link)=" << fs::exists(fs::symlink_status(root/"link")) << "\n";
    }
    {
        // 4) remove_all on root with symlink: does it follow? count and check target preserved
        fs::path root = fs::temp_directory_path() / "symorder_4";
        fs::remove_all(root);
        fs::create_directories(root / "real" / "sub");
        std::ofstream(root / "real" / "sub" / "f.txt") << "x";
        fs::create_directory_symlink(root / "real", root / "link");
        auto n = fs::remove_all(root);
        std::cout << "[4] remove_all(root)=" << n << " root_exists=" << fs::exists(root) << "\n";
    }
    {
        // 5) swap roles: name the symlink "real" and the dir "link"
        fs::path root = fs::temp_directory_path() / "symorder_5";
        fs::remove_all(root);
        fs::create_directories(root / "link" / "sub");
        std::ofstream(root / "link" / "sub" / "file.txt");
        fs::create_directory_symlink(root / "link", root / "real");   // "real" is now the symlink
        std::cout << "[5] swapped roles (name 'real' = symlink, 'link' = dir), none:\n";
        for (auto& e : fs::recursive_directory_iterator(root, fs::directory_options::none))
            std::cout << "   " << e.path().lexically_relative(root).generic_string() << "\n";
        std::cout << "[5] follow:\n";
        for (auto& e : fs::recursive_directory_iterator(root, fs::directory_options::follow_directory_symlink))
            std::cout << "   " << e.path().lexically_relative(root).generic_string() << "\n";
        fs::remove_all(root);
    }
    return 0;
}
