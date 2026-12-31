#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    fs::file_status st = fs::status("/etc/hostname", ec);
    fs::file_status ns = fs::file_status(fs::file_type::not_found);
    std::printf("known=%d err_known=%d\n", (int)fs::status_known(st), (int)fs::status_known(ns));
    return 0;
}
