// rename — P0218R1 [fs.op.rename]
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    { FILE* f = std::fopen("a", "w"); std::fputs("hello", f); std::fclose(f); }
    fs::rename("a", "b", ec);
    std::printf("mv=%d a_gone=%d content=%llu ec=%d\n", (int)fs::exists("b"), (int)fs::exists("a"),
                (unsigned long long)fs::file_size("b"), (int)ec.value());
    // rename onto existing regular file: POSIX rename replaces destination
    { FILE* f = std::fopen("c", "w"); std::fputs("world!!", f); std::fclose(f); }
    fs::rename("b", "c", ec);
    std::printf("replace=%d b_gone=%d size=%llu\n", (int)fs::exists("c"), (int)fs::exists("b"),
                (unsigned long long)fs::file_size("c"));
    // rename missing source -> error
    fs::rename("missing", "z", ec);
    std::printf("missing_ec=%d z=%d\n", (int)(ec.value() != 0), (int)fs::exists("z"));
    bool threw = false;
    try { fs::rename("missing", "z"); } catch (const fs::filesystem_error&) { threw = true; }
    std::printf("threw=%d\n", (int)threw);
    // rename into missing parent dir -> error
    fs::rename("c", "nodir/x", ec);
    std::printf("badparent_ec=%d c_alive=%d\n", (int)(ec.value() != 0), (int)fs::exists("c"));
    // rename directory
    fs::create_directories("d1/sub", ec);
    fs::rename("d1", "d2", ec);
    std::printf("dir_mv=%d d1_gone=%d sub=%d\n", (int)fs::exists("d2"), (int)fs::exists("d1"), (int)fs::exists("d2/sub"));
    fs::remove("c"); fs::remove_all("d2");
    return 0;
}
