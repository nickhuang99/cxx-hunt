// is_empty — P0218R1 [fs.op.is.empty]
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    { FILE* f = std::fopen("empty", "w"); std::fclose(f); }
    { FILE* f = std::fopen("full", "w"); std::fputs("x", f); std::fclose(f); }
    fs::create_directory("ed", ec);
    fs::create_directories("nd/sub", ec);
    std::printf("empty_file=%d full_file=%d\n", (int)fs::is_empty("empty"), (int)fs::is_empty("full"));
    std::printf("empty_dir=%d nonempty_dir=%d\n", (int)fs::is_empty("ed"), (int)fs::is_empty("nd"));
    // is_empty(p) judges status(p): a symlink to an empty file reads as empty;
    // a symlink to a full file is not empty
    fs::create_symlink("empty", "s", ec);
    fs::create_symlink("full", "s2", ec);
    std::printf("sym_to_empty=%d sym_to_full=%d\n", (int)fs::is_empty("s"), (int)fs::is_empty("s2"));
    // missing -> error; ec overload returns false and sets ec
    bool r = fs::is_empty("missing", ec);
    std::printf("missing=%d ec_ok=%d\n", (int)r, (int)(ec.value() != 0));
    bool threw = false;
    try { (void)fs::is_empty("missing"); } catch (const fs::filesystem_error&) { threw = true; }
    std::printf("threw=%d\n", (int)threw);
    fs::remove("s"); fs::remove("s2"); fs::remove("empty"); fs::remove("full"); fs::remove("ed"); fs::remove_all("nd");
    return 0;
}
