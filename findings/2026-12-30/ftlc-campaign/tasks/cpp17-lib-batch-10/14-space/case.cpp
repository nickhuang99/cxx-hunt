// space — P0218R1 [fs.op.space]
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    fs::space_info si = fs::space(".", ec);
    std::printf("ec=%d cap_pos=%d free_pos=%d avail_pos=%d\n", (int)ec.value(),
                (int)(si.capacity > 0), (int)(si.free > 0), (int)(si.available > 0));
    std::printf("le=%d cap_ge_free=%d free_ge_avail=%d\n",
                (int)(si.available <= si.free), (int)(si.capacity >= si.free), (int)(si.free >= si.available));
    // root "/" as well: the same filesystem must report the same capacity family
    fs::space_info sr = fs::space("/", ec);
    std::printf("root_cap_pos=%d root_ec=%d\n", (int)(sr.capacity > 0), (int)ec.value());
    // missing path -> error, all members set to -1 (uintmax max)
    fs::space_info sm = fs::space("no_such_path_xyz", ec);
    std::printf("missing_ec=%d all_neg=%d\n", (int)(ec.value() != 0),
                (int)(sm.capacity == (std::uintmax_t)-1 && sm.free == (std::uintmax_t)-1 && sm.available == (std::uintmax_t)-1));
    bool threw = false;
    try { (void)fs::space("no_such_path_xyz"); } catch (const fs::filesystem_error&) { threw = true; }
    std::printf("threw=%d\n", (int)threw);
    return 0;
}
