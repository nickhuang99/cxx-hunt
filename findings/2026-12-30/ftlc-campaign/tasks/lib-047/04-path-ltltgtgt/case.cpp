// filesystem::path operator<< >> (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/path/operator_ltltgtgt.html
#include <filesystem>
#include <sstream>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ std::ostringstream os; os << fs::path("a/b c"); std::string s = os.str();
  std::istringstream is(s); fs::path p; is >> p; printf("%s\n", p.string().c_str()); return 0; }
