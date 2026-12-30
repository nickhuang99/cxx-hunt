// is_character_file — P0218R1 [fs.op.is.char.file]
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    { FILE* f = std::fopen("f", "w"); std::fclose(f); }
    fs::create_directory("d", ec);
    std::printf("char_dev=%d block_dev=%d reg=%d dir=%d\n",
                (int)fs::is_character_file("/dev/null"), (int)fs::is_character_file("/dev/sda"),
                (int)fs::is_character_file("f"), (int)fs::is_character_file("d"));
    bool st_ov = fs::is_character_file(fs::status("/dev/null"));
    bool p_ov = fs::is_character_file("/dev/null");
    std::printf("status_agree=%d\n", (int)(st_ov == p_ov));
    bool m = fs::is_character_file("missing", ec);
    std::printf("missing=%d missing_ec=%d\n", (int)m, (int)(ec.value() != 0));
    fs::remove("f"); fs::remove("d");
    return 0;
}
