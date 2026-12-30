// resize_file — P0218R1 [fs.op.resize.file]
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    { FILE* f = std::fopen("f", "wb"); std::fputs("abcdef", f); std::fclose(f); }
    fs::resize_file("f", 3, ec);
    std::printf("shrink=%llu ec=%d\n", (unsigned long long)fs::file_size("f"), (int)ec.value());
    { FILE* f = std::fopen("f", "rb"); char buf[16] = {0}; size_t n = std::fread(buf, 1, 8, f); std::fclose(f);
      std::printf("content=%.*s n=%d\n", (int)n, buf, (int)n); }
    fs::resize_file("f", 8, ec);
    std::printf("grow=%llu ec=%d\n", (unsigned long long)fs::file_size("f"), (int)ec.value());
    // zero-size
    fs::resize_file("f", 0, ec);
    std::printf("zero=%llu\n", (unsigned long long)fs::file_size("f"));
    // missing -> error
    fs::resize_file("missing", 4, ec);
    std::printf("missing_ec=%d\n", (int)(ec.value() != 0));
    bool threw = false;
    try { fs::resize_file("missing", 4); } catch (const fs::filesystem_error&) { threw = true; }
    std::printf("threw=%d\n", (int)threw);
    // directory -> error
    fs::create_directory("d", ec);
    fs::resize_file("d", 0, ec);
    std::printf("dir_ec=%d\n", (int)(ec.value() != 0));
    fs::remove("f"); fs::remove("d");
    return 0;
}
