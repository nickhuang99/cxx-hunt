// temp_directory_path — P0218R1 [fs.op.temp.dir.path]
#include <filesystem>
#include <cstdio>
#include <cstdlib>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    fs::path p = fs::temp_directory_path(ec);
    std::printf("ec=%d nonexistent=%d\n", (int)ec.value(), (int)p.empty());
    const char* t = std::getenv("TMPDIR");
    // The sandbox sets TMPDIR; spec: return a directory suitable for temporary files,
    // TMPDIR is taken into account (POSIX / cppreference note).
    std::printf("matches_env=%d is_dir=%d abs=%d\n",
                (int)(t && p == fs::path(t)), (int)fs::is_directory(p), (int)p.is_absolute());
    fs::path q = fs::temp_directory_path();
    std::printf("same_twice=%d\n", (int)(p == q));
    // writing a temp file into it must work
    fs::path f = p / "batch10_tmp_probe.txt";
    { FILE* fp = std::fopen(f.c_str(), "w"); std::fputs("ok", fp); std::fclose(fp); }
    std::printf("writable=%d\n", (int)fs::exists(f));
    fs::remove(f);
    return 0;
}
