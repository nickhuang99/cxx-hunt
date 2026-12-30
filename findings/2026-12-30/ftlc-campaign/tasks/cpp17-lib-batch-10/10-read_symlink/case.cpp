// read_symlink — P0218R1 [fs.op.read.symlink]
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    { FILE* f = std::fopen("t", "w"); std::fclose(f); }
    fs::create_symlink("t", "s", ec);
    fs::create_symlink("/nowhere/abs_target", "s_abs", ec);
    fs::create_symlink("sub/rel", "s_rel", ec);
    std::printf("rel=%s\n", fs::read_symlink("s").string().c_str());
    std::printf("abs=%s\n", fs::read_symlink("s_abs", ec).string().c_str());
    std::printf("nested=%s ec=%d\n", fs::read_symlink("s_rel").string().c_str(), (int)ec.value());
    // not a symlink -> error
    auto r = fs::read_symlink("t", ec);
    std::printf("not_sym=%d empty=%d\n", (int)r.empty(), (int)(ec.value() != 0));
    auto r2 = fs::read_symlink("missing", ec);
    std::printf("missing_empty=%d ec_ok=%d\n", (int)r2.empty(), (int)(ec.value() != 0));
    bool threw = false;
    try { (void)fs::read_symlink("t"); } catch (const fs::filesystem_error&) { threw = true; }
    std::printf("threw=%d\n", (int)threw);
    fs::remove("s"); fs::remove("s_abs"); fs::remove("s_rel"); fs::remove("t");
    return 0;
}
