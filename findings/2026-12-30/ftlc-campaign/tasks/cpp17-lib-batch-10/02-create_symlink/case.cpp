// create_symlink / create_directory_symlink — P0218R1 [fs.op.create.symlink]
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    { FILE* f = std::fopen("t.txt", "w"); std::fputs("xy", f); std::fclose(f); }
    fs::create_directory("d", ec);
    fs::create_symlink("t.txt", "s.txt", ec);
    std::printf("sym ec=%d is_symlink=%d is_reg=%d\n", (int)ec.value(),
                (int)fs::is_symlink(fs::symlink_status("s.txt")),
                (int)fs::is_regular_file(fs::status("s.txt")));
    std::printf("read=%s target=%s size=%llu\n", fs::read_symlink("s.txt").string().c_str(),
                fs::canonical("s.txt").filename().string().c_str(),
                (unsigned long long)fs::file_size("s.txt", ec));
    fs::create_directory_symlink("d", "ds", ec);
    std::printf("dirsym ec=%d target=%s is_dir=%d\n", (int)ec.value(),
                fs::read_symlink("ds").string().c_str(),
                (int)fs::is_directory(fs::status("ds")));
    // dangling symlink: create succeeds, status reports not found
    fs::create_symlink("no_such_target", "dangling", ec);
    std::printf("dangling ec=%d status_exists=%d is_symlink=%d\n", (int)ec.value(),
                (int)fs::exists(fs::status("dangling")),
                (int)fs::is_symlink(fs::symlink_status("dangling")));
    // error: existing destination
    fs::create_symlink("t.txt", "s.txt", ec);
    std::printf("dup ec=%d\n", (int)(ec.value() != 0));
    bool threw = false;
    try { fs::create_directory_symlink("d", "no/dir/x"); } catch (const fs::filesystem_error&) { threw = true; }
    std::printf("badparent_threw=%d\n", (int)threw);
    fs::remove("s.txt"); fs::remove("ds"); fs::remove("dangling"); fs::remove("t.txt"); fs::remove("d");
    return 0;
}
