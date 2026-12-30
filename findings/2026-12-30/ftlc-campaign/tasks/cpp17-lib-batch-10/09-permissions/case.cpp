// permissions — P0218R1 [fs.op.permissions]
#include <filesystem>
#include <cstdio>
#include <sys/stat.h>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    { FILE* f = std::fopen("f", "w"); std::fclose(f); }
    std::printf("readable=%d\n", (int)(fs::status("f").permissions() != fs::perms::unknown));
    fs::permissions("f", fs::perms::owner_read | fs::perms::owner_write, fs::perm_options::replace, ec);
    std::printf("replace_ec=%d\n", (int)ec.value());
    auto p1 = fs::status("f").permissions();
    std::printf("is_0600=%d\n", (int)(p1 == (fs::perms::owner_read | fs::perms::owner_write)));
    // cross-check with POSIX chmod result (mode bits 0..0777)
    struct stat st{};
    ::stat("f", &st);
    std::printf("posix_mode_600=%d\n", (int)((st.st_mode & 0777) == 0600));
    fs::permissions("f", fs::perms::owner_exec, fs::perm_options::add, ec);
    auto p2 = fs::status("f").permissions();
    std::printf("add_exec=%d ec=%d\n", (int)(p2 == (fs::perms::owner_read | fs::perms::owner_write | fs::perms::owner_exec)), (int)ec.value());
    fs::permissions("f", fs::perms::owner_exec, fs::perm_options::remove, ec);
    auto p3 = fs::status("f").permissions();
    std::printf("rm_exec=%d\n", (int)(p3 == p1));
    // not_supported combination is not portable; only check error reporting on missing
    fs::permissions("missing", fs::perms::owner_read, ec);
    std::printf("missing_ec=%d\n", (int)(ec.value() != 0));
    bool threw = false;
    try { fs::permissions("missing", fs::perms::owner_read, fs::perm_options::replace); } catch (const fs::filesystem_error&) { threw = true; }
    std::printf("threw=%d\n", (int)threw);
    fs::permissions("f", fs::perms::owner_read | fs::perms::owner_write, fs::perm_options::replace, ec);
    fs::remove("f");
    return 0;
}
