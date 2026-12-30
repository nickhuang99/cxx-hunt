// hard_link_count — P0218R1 [fs.op.hard.link.count]
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    { FILE* f = std::fopen("a", "w"); std::fclose(f); }
    std::printf("init=%lu\n", (unsigned long)fs::hard_link_count("a", ec));
    fs::create_hard_link("a", "b", ec);
    fs::create_hard_link("a", "c", ec);
    std::printf("after2=%lu ec=%d\n", (unsigned long)fs::hard_link_count("a"), (int)ec.value());
    fs::remove("b");
    std::printf("after_rm=%lu\n", (unsigned long)fs::hard_link_count("a", ec));
    auto r = fs::hard_link_count("missing", ec);
    std::printf("missing_ec=%d\n", (int)(ec.value() != 0));
    (void)r;
    bool threw = false;
    try { (void)fs::hard_link_count("missing"); } catch (const fs::filesystem_error&) { threw = true; }
    std::printf("threw=%d\n", (int)threw);
    fs::remove("c"); fs::remove("a");
    return 0;
}
