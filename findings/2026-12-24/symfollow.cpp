#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>
namespace fs = std::filesystem;

int main()
{
    // Q1: does the walk order depend on names (lexical) or on directory order (readdir)?
    // Create symlink FIRST, real dir SECOND, but names z_link / a_real.
    fs::path root = fs::temp_directory_path() / "symfollow_q1";
    fs::remove_all(root);
    fs::create_directories(root);
    fs::create_directory_symlink(root / "a_real", root / "z_link"); // dangling for now
    fs::create_directories(root / "a_real" / "sub");
    std::ofstream(root / "a_real" / "sub" / "f.txt") << "x";
    std::cout << "[q1] names: a_real(dir) z_link(link), created link first\n  order: ";
    for (auto& e : fs::directory_iterator(root)) std::cout << e.path().filename().string() << " ";
    std::cout << "\n";

    // Q2: what happens if the walk visits the REAL directory first and then the LINK, with follow_directory_symlink:
    // does it list the subtree twice (yes)? Count entries.
    fs::path r2 = fs::temp_directory_path() / "symfollow_q2";
    fs::remove_all(r2);
    fs::create_directories(r2 / "areal" / "sub");
    std::ofstream(r2 / "areal" / "sub" / "file.txt");
    fs::create_directory_symlink(r2 / "areal", r2 / "zlink");
    int n_none=0, n_follow=0;
    for (auto& e : fs::recursive_directory_iterator(r2, fs::directory_options::none)) { (void)e; ++n_none; }
    for (auto& e : fs::recursive_directory_iterator(r2, fs::directory_options::follow_directory_symlink)) { (void)e; ++n_follow; }
    std::cout << "[q2] areal first, zlink second: entries none=" << n_none << " follow=" << n_follow << "\n";

    // Q3: if you rename so the symlink sorts first (aaa_link) and real last (zzz_real)?
    fs::path r3 = fs::temp_directory_path() / "symfollow_q3";
    fs::remove_all(r3);
    fs::create_directories(r3 / "zzz_real" / "sub");
    std::ofstream(r3 / "zzz_real" / "sub" / "file.txt");
    fs::create_directory_symlink(r3 / "zzz_real", r3 / "aaa_link");
    n_none=0; n_follow=0;
    for (auto& e : fs::recursive_directory_iterator(r3, fs::directory_options::none)) ++n_none;
    for (auto& e : fs::recursive_directory_iterator(r3, fs::directory_options::follow_directory_symlink)) ++n_follow;
    std::cout << "[q3] aaa_link first, zzz_real second: entries none=" << n_none << " follow=" << n_follow << "\n";
    std::cout << "[q3] follow listing:\n";
    for (auto& e : fs::recursive_directory_iterator(r3, fs::directory_options::follow_directory_symlink))
        std::cout << "   " << e.path().lexically_relative(r3).generic_string() << "\n";

    // Q4: remove_all on a tree with a directory symlink: does it remove the LINK only or the target?
    fs::path r4 = fs::temp_directory_path() / "symfollow_q4";
    fs::remove_all(r4);
    fs::create_directories(r4 / "keep" / "sub");
    std::ofstream(r4 / "keep" / "sub" / "f.txt") << "data";
    fs::create_directories(r4 / "root");
    fs::create_directory_symlink(r4 / "keep", r4 / "root" / "link");
    auto n = fs::remove_all(r4 / "root");
    std::cout << "[q4] remove_all(root)= " << n << " link-removed=" << !fs::exists(fs::symlink_status(r4/"root"/"link"))
              << " target-still-exists=" << fs::exists(r4/"keep"/"sub"/"f.txt")
              << " (target file kept -> symlink itself removed, target NOT followed)\n";
    fs::remove_all(r4);
    return 0;
}
