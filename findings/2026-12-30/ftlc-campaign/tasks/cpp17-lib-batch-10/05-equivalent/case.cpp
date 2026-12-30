// equivalent — P0218R1 [fs.op.equivalent]
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    { FILE* f = std::fopen("a", "w"); std::fputs("1", f); std::fclose(f); }
    { FILE* f = std::fopen("b", "w"); std::fputs("1", f); std::fclose(f); }
    fs::create_hard_link("a", "a_link", ec);
    fs::create_symlink("a", "a_sym", ec);
    std::printf("hardlink=%d\n", (int)fs::equivalent("a", "a_link"));
    std::printf("symlink_target=%d\n", (int)fs::equivalent("a", "a_sym"));
    std::printf("diff_files=%d\n", (int)fs::equivalent("a", "b"));
    std::printf("self=%d\n", (int)fs::equivalent("a", "a"));
    // missing path: ec set, returns false
    bool r = fs::equivalent("a", "missing", ec);
    std::printf("missing=%d ec=%d\n", (int)r, (int)(ec.value() != 0));
    bool threw = false;
    try { bool r2 = fs::equivalent("missing", "a"); (void)r2; } catch (const fs::filesystem_error&) { threw = true; }
    std::printf("missing_threw=%d\n", (int)threw);
    fs::remove("a_sym"); fs::remove("a_link"); fs::remove("a"); fs::remove("b");
    return 0;
}
