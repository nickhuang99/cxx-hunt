// exists — P0218R1 [fs.op.exists]
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    { FILE* f = std::fopen("f.txt", "w"); std::fclose(f); }
    fs::create_directory("d", ec);
    fs::create_symlink("f.txt", "s_ok", ec);
    fs::create_symlink("nope", "s_bad", ec);
    std::printf("file=%d dir=%d\n", (int)fs::exists("f.txt"), (int)fs::exists("d"));
    std::printf("sym_ok=%d sym_dangling=%d status_dangling=%d\n",
                (int)fs::exists("s_ok"), (int)fs::exists("s_bad"),
                (int)fs::exists(fs::status("s_bad")));
    std::printf("missing=%d empty=%d\n", (int)fs::exists("missing"), (int)fs::exists(fs::path()));
    std::printf("ec_clear=%d ec=%d\n", (int)fs::exists("missing", ec), (int)ec.value());
    // file_status overload
    fs::file_status st = fs::status("f.txt");
    std::printf("status_overload=%d not_found=%d\n", (int)fs::exists(st),
                (int)fs::exists(fs::file_status(fs::file_type::not_found)));
    // symlink_status overload
    std::printf("symstat_overload=%d\n", (int)fs::exists(fs::symlink_status("s_bad")));
    fs::remove("s_ok"); fs::remove("s_bad"); fs::remove("f.txt"); fs::remove("d");
    return 0;
}
