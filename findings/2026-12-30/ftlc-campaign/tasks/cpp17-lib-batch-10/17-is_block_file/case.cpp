// is_block_file — P0218R1 [fs.op.is.block.file]
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    { FILE* f = std::fopen("f", "w"); std::fclose(f); }
    fs::create_directory("d", ec);
    // /dev/sda is a block device on this host (stat-able); /dev/null is a character device
    std::printf("block_dev=%d char_dev=%d reg=%d dir=%d\n",
                (int)fs::is_block_file("/dev/sda"), (int)fs::is_block_file("/dev/null"),
                (int)fs::is_block_file("f"), (int)fs::is_block_file("d"));
    // path overload vs file_status overload must agree
    bool st_ov = fs::is_block_file(fs::status("/dev/sda"));
    bool p_ov = fs::is_block_file("/dev/sda");
    std::printf("status_agree=%d\n", (int)(st_ov == p_ov));
    bool m = fs::is_block_file("missing", ec);
    std::printf("missing=%d missing_ec=%d\n", (int)m, (int)(ec.value() != 0));
    bool de = fs::is_block_file("d", ec);
    std::printf("d=%d d_ec=%d\n", (int)de, (int)ec.value());
    fs::remove("f"); fs::remove("d");
    return 0;
}
