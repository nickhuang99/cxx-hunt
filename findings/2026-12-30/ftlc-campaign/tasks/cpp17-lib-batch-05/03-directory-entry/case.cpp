// 03-directory-entry — std::filesystem::directory_entry (cppreference filesystem/directory_entry)
#include <filesystem>
#include <fstream>
#include <cstdio>
#include <algorithm>
#include <vector>
#include <string>
namespace fs = std::filesystem;
int main(){
  std::error_code ec;
  fs::create_directories("rt/sub", ec);
  { std::ofstream o("rt/file.txt"); o << "abc"; }
  fs::create_symlink("file.txt", "rt/link", ec);
  std::vector<std::string> names;
  for (const fs::directory_entry& e : fs::directory_iterator("rt")) {
    std::string n = e.path().filename().string();
    bool ex = e.exists();
    bool isr = e.is_regular_file();
    bool isd = e.is_directory();
    bool issym = e.is_symlink();
    auto st = e.status();
    auto sst = e.symlink_status();
    names.push_back(n + ":" + std::to_string((int)ex) + "," + std::to_string((int)isr) + "," +
                   std::to_string((int)isd) + "," + std::to_string((int)issym) + "," +
                   std::to_string((int)(st.type() == fs::file_type::regular)) + "," +
                   std::to_string((int)(sst.type() == fs::file_type::symlink)));
  }
  std::sort(names.begin(), names.end());
  for (auto& s : names) std::printf("%s\n", s.c_str());
  // direct constructor and refresh
  { std::ofstream o("rt/file.txt"); o << "abcdef"; }
  fs::directory_entry de("rt/file.txt", ec);
  std::printf("de ctor ec=%d size=%llu\n", ec.value(), (unsigned long long)de.file_size(ec));
  std::printf("de path=%s\n", de.path().string().c_str());
  std::printf("de op_path=%d\n", (int)(de == fs::directory_entry("rt/file.txt") ? 1 : 0));
  std::printf("de refresh=%d\n", (int)(de.refresh(ec), ec.value() == 0));
  // non-existent entry: exists() false (no throw) with error overload
  fs::directory_entry missing("rt/nope", ec);
  std::printf("missing exists=%d\n", (int)missing.exists(ec));
  // file_size throwing overload on dir / status_known
  std::printf("status_known=%d\n", (int)fs::status_known(de.status()));
  return 0;
}
