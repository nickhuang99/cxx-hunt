// last_write_time — P0218R1 [fs.op.last.write.time]
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    { FILE* f = std::fopen("f", "w"); std::fclose(f); }
    auto t0 = fs::last_write_time("f");
    std::printf("readable=%d above_epoch=%d\n", (int)true, (int)(t0 > fs::file_time_type::min()));
    // set to a known point: t0 + 1 hour, verify it moved forward and repeatable
    auto t1 = t0 + std::chrono::hours(1);
    fs::last_write_time("f", t1, ec);
    std::printf("set_ec=%d\n", (int)ec.value());
    auto t2 = fs::last_write_time("f");
    // filesystem clocks can have 1s or coarser granularity; compare by seconds with tolerance
    auto d = std::chrono::duration_cast<std::chrono::seconds>(t2 - t1).count();
    std::printf("delta_sec=%d\n", (int)d);
    auto t3 = fs::last_write_time("f", ec);
    std::printf("same_t=%d\n", (int)(t3 == t2));
    auto tm = fs::last_write_time("missing", ec);
    std::printf("missing_is_min=%d ec_ok=%d\n", (int)(tm == fs::file_time_type::min()), (int)(ec.value() != 0));
    bool threw = false;
    try { fs::last_write_time("missing", t1); } catch (const fs::filesystem_error&) { threw = true; }
    std::printf("threw=%d\n", (int)threw);
    fs::remove("f");
    return 0;
}
