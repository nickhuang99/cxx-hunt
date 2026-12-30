// status / symlink_status — P0218R1 [fs.op.status], [fs.op.symlink.status]
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
static const char* kind(fs::file_type t) {
    switch (t) {
        case fs::file_type::regular: return "regular";
        case fs::file_type::directory: return "directory";
        case fs::file_type::symlink: return "symlink";
        case fs::file_type::block: return "block";
        case fs::file_type::character: return "character";
        case fs::file_type::fifo: return "fifo";
        case fs::file_type::not_found: return "not_found";
        case fs::file_type::none: return "none";
        default: return "other";
    }
}
int main() {
    std::error_code ec;
    { FILE* f = std::fopen("f", "w"); std::fclose(f); }
    fs::create_directory("d", ec);
    fs::create_symlink("f", "s", ec);
    fs::create_symlink("missing", "s_bad", ec);
    std::printf("f=%s d=%s\n", kind(fs::status("f").type()), kind(fs::status("d").type()));
    std::printf("s_status=%s s_symstat=%s\n", kind(fs::status("s").type()), kind(fs::symlink_status("s").type()));
    std::printf("dangling_status=%s dangling_symstat=%s\n",
                kind(fs::status("s_bad").type()), kind(fs::symlink_status("s_bad").type()));
    auto st = fs::status("missing", ec);
    std::printf("missing=%s ec=%d known=%d\n", kind(st.type()), (int)ec.value(), (int)fs::status_known(st));
    // file_status operations
    std::printf("is_dir=%d is_reg=%d is_sym=%d\n", (int)fs::is_directory(fs::status("d")),
                (int)fs::is_regular_file(fs::status("f")), (int)fs::is_symlink(fs::symlink_status("s")));
    // perms present on existing file
    std::printf("perms_not_unknown=%d\n", (int)(fs::status("f").permissions() != fs::perms::unknown));
    fs::remove("s"); fs::remove("s_bad"); fs::remove("f"); fs::remove("d");
    return 0;
}
