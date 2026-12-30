// file_size — P0218R1 [fs.op.file.size]
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    { FILE* f = std::fopen("f.bin", "wb"); for (int i = 0; i < 123; ++i) std::fputc('x', f); std::fclose(f); }
    fs::create_directory("d", ec);
    fs::create_symlink("f.bin", "s", ec);
    std::printf("size=%llu\n", (unsigned long long)fs::file_size("f.bin"));
    std::printf("sym_size=%llu\n", (unsigned long long)fs::file_size("s", ec));
    // directory: error
    auto r = fs::file_size("d", ec);
    std::printf("dir=%llu ec_ok=%d\n", (unsigned long long)r, (int)(ec.value() != 0));
    auto r2 = fs::file_size("missing", ec);
    std::printf("missing=%llu ec_ok=%d\n", (unsigned long long)r2, (int)(ec.value() != 0));
    bool threw = false;
    try { (void)fs::file_size("missing"); } catch (const fs::filesystem_error&) { threw = true; }
    std::printf("threw=%d\n", (int)threw);
    fs::remove("s"); fs::remove("f.bin"); fs::remove("d");
    return 0;
}
