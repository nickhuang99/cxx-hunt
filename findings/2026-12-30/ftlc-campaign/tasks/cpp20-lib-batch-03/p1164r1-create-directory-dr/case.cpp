// P1164R1 — DR17: Make std::create_directory() intuitive
// cppreference: filesystem/create_directory — "if p already exists: return false, no error,
//   even when p is an existing directory; error only for a non-directory existing path"
// Note: P1164R1 was applied as a DR against C++17 -> behavior is the C++20 semantics.
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>
#include <unistd.h>

namespace fs = std::filesystem;

int main() {
    std::string root = "/tmp/ftlc-b03-p1164-" + std::to_string((long)getpid());
    fs::path base = root;
    fs::remove_all(base);
    bool made = fs::create_directory(base);
    // create_directory on an existing directory -> false, ec must be clear
    std::error_code ec;
    bool again = fs::create_directory(base, ec);
    // P1164R1: a path that exists as a *file* -> return false AND set ec (EINVAL/EEXIST-ish)
    fs::path f = base / "file.txt";
    { std::ofstream o(f.string()); o << "x"; }
    std::error_code ec2;
    bool onfile = fs::create_directory(f, ec2);
    // create_directories on an existing dir -> false, no error
    std::error_code ec3;
    bool dirs = fs::create_directories(base, ec3);
    std::printf("made=%d again=%d ec_clear=%d onfile=%d ec2_set=%d dirs=%d ec3_clear=%d\n",
                (int)made, (int)again, (int)!ec, (int)onfile, (int)(bool)ec2,
                (int)dirs, (int)!ec3);
    fs::remove_all(base);
    return 0;
}
