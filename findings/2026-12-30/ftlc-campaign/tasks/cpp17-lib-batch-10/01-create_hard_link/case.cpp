// create_hard_link — P0218R1 [fs.op.create_hard.link]
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    { FILE* f = std::fopen("a.txt", "w"); std::fputs("0123456789", f); std::fclose(f); }
    fs::create_hard_link("a.txt", "b.txt", ec);
    std::printf("link ec=%d same_ino=%d nlink=%lu\n", (int)ec.value(),
                fs::equivalent("a.txt", "b.txt", ec) ? 1 : 0,
                (unsigned long)fs::hard_link_count("a.txt", ec));
    std::printf("size_b=%llu\n", (unsigned long long)fs::file_size("b.txt", ec));
    // error paths
    fs::create_hard_link("missing.txt", "c.txt", ec);
    std::printf("missing=%d ec=%d\n", (int)fs::exists("c.txt") , (int)ec.value());
    fs::create_hard_link("a.txt", "b.txt", ec);
    std::printf("exists_overwrite ec=%d\n", (int)ec.value());
    fs::create_hard_link("a.txt", "no/such/dir/x.txt", ec);
    std::printf("badparent=%d\n", (int)(bool)ec);
    bool threw = false;
    try { fs::create_hard_link("nope", "d.txt"); } catch (const fs::filesystem_error& e) { threw = true; std::printf("throw_code=%d\n", e.code().value()); }
    std::printf("threw=%d\n", (int)threw);
    fs::remove("a.txt"); fs::remove("b.txt"); fs::remove("c.txt"); fs::remove("d.txt");
    return 0;
}
