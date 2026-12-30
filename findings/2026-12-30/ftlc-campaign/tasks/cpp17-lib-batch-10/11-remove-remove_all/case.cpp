// remove / remove_all — P0218R1 [fs.op.remove], [fs.op.remove.all]
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    { FILE* f = std::fopen("f", "w"); std::fclose(f); }
    bool r1 = fs::remove("f");
    std::printf("remove=%d gone=%d\n", (int)r1, (int)!fs::exists("f"));
    bool r2 = fs::remove("f", ec);
    std::printf("remove_again=%d ec=%d\n", (int)r2, (int)ec.value());
    // non-empty directory: remove fails
    fs::create_directories("tree/a/b", ec);
    { FILE* f = std::fopen("tree/a/b/x", "w"); std::fclose(f); }
    { FILE* f = std::fopen("tree/y", "w"); std::fclose(f); }
    bool r3 = fs::remove("tree", ec);
    std::printf("rm_nonempty_dir=%d ec_ok=%d\n", (int)r3, (int)(ec.value() != 0));
    auto n = fs::remove_all("tree", ec);
    std::printf("remove_all=%llu gone=%d ec=%d\n", (unsigned long long)n, (int)!fs::exists("tree"), (int)ec.value());
    std::printf("remove_all_missing=%llu\n", (unsigned long long)fs::remove_all("tree", ec));
    // empty directory remove
    fs::create_directory("e", ec);
    bool r4 = fs::remove("e");
    std::printf("rm_empty_dir=%d gone=%d\n", (int)r4, (int)!fs::exists("e"));
    bool threw = false;
    try { (void)fs::remove_all("missing_dir_xyz"); } catch (const fs::filesystem_error&) { threw = true; }
    std::printf("threw=%d\n", (int)threw);
    // symlink: remove removes the link, not the target
    { FILE* f = std::fopen("target", "w"); std::fclose(f); }
    fs::create_symlink("target", "sym", ec);
    fs::remove("sym", ec);
    std::printf("sym_gone=%d target_alive=%d\n", (int)!fs::exists("sym"), (int)fs::exists("target"));
    fs::remove("target");
    return 0;
}
