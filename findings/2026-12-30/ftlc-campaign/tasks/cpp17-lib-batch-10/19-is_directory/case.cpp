// is_directory — P0218R1 [fs.op.is.directory]
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    { FILE* f = std::fopen("f", "w"); std::fclose(f); }
    fs::create_directories("d/sub", ec);
    fs::create_symlink("d", "ds", ec);        // symlink to directory
    fs::create_symlink("missing", "s_bad", ec);
    std::printf("dir=%d sub=%d\n", (int)fs::is_directory("d"), (int)fs::is_directory("d/sub"));
    std::printf("file=%d\n", (int)fs::is_directory("f"));
    std::printf("sym_to_dir=%d symstatus_is_dir=%d\n",
                (int)fs::is_directory("ds"), (int)fs::is_directory(fs::symlink_status("ds")));
    std::printf("dangling=%d missing=%d\n", (int)fs::is_directory("s_bad"), (int)fs::is_directory("missing", ec));
    std::printf("ec_ok=%d status_agree=%d\n", (int)(ec.value() != 0),
                (int)(fs::is_directory(fs::status("d")) == fs::is_directory("d")));
    fs::remove("ds"); fs::remove("s_bad"); fs::remove("f"); fs::remove_all("d");
    return 0;
}
