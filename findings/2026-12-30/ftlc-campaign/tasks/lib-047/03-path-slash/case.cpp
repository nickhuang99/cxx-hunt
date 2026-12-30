// filesystem::path::operator/ (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/path/operator_slash.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::path p = fs::path("a") / "b" / fs::path("c.txt");
  fs::path q = fs::path("x") / "/abs"; printf("%s %s\n", p.string().c_str(), q.string().c_str()); return 0; }
