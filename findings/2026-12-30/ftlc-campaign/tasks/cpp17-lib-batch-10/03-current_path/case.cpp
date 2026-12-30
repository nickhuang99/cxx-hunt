// current_path — P0218R1 [fs.op.current.path]
#include <filesystem>
#include <cstdio>
#include <sys/stat.h>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    fs::path orig = fs::current_path();
    std::printf("abs=%d\n", (int)orig.is_absolute());
    fs::create_directory("sub", ec);
    fs::current_path("sub", ec);
    fs::path now = fs::current_path();
    std::printf("chdir_ok=%d\n", (int)ec.value() == 0 && now.filename() == "sub");
    // current_path(p) on a missing dir: error, path unchanged
    fs::current_path("nope_missing", ec);
    std::printf("missing_ec=%d unchanged=%d\n", (int)(ec.value() != 0), (int)(fs::current_path() == now));
    bool threw = false;
    try { fs::current_path("nope_missing"); } catch (const fs::filesystem_error&) { threw = true; }
    std::printf("missing_threw=%d\n", (int)threw);
    // current_path(p) onto a regular file: error
    { FILE* f = std::fopen("f.txt", "w"); std::fclose(f); }
    fs::current_path("f.txt", ec);
    std::printf("file_ec=%d\n", (int)(ec.value() != 0));
    fs::current_path(orig, ec);
    std::printf("restore=%d\n", (int)(fs::current_path() == orig));
    fs::remove("sub/f.txt"); fs::remove("sub");
    return 0;
}
