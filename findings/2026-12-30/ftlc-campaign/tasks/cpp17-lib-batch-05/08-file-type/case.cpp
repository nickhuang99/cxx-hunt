// 08-file-type — std::filesystem::file_type enum
#include <filesystem>
#include <cstdio>
#include <fstream>
namespace fs = std::filesystem;
static int is_known(fs::file_type t){
  switch (t) {
    case fs::file_type::none: case fs::file_type::not_found: case fs::file_type::regular:
    case fs::file_type::directory: case fs::file_type::symlink: case fs::file_type::block:
    case fs::file_type::character: case fs::file_type::fifo: case fs::file_type::socket:
    case fs::file_type::unknown: return 1;
  }
  return 0;
}
int main(){
  std::printf("distinct=%d %d %d %d\n", (int)(fs::file_type::none != fs::file_type::not_found),
              (int)(fs::file_type::regular != fs::file_type::directory), (int)(fs::file_type::fifo != fs::file_type::socket),
              (int)(fs::file_type::block != fs::file_type::character));
  std::printf("known=%d %d\n", is_known(fs::file_type::regular), is_known(fs::file_type::unknown));
  std::error_code ec;
  { std::ofstream o("f.txt"); o << "1"; }
  fs::create_directory("d", ec);
  fs::create_symlink("f.txt", "l", ec);
  std::printf("reg=%d dir=%d sym=%d nf=%d\n",
              (int)(fs::status("f.txt").type() == fs::file_type::regular),
              (int)(fs::status("d").type() == fs::file_type::directory),
              (int)(fs::symlink_status("l").type() == fs::file_type::symlink),
              (int)(fs::status("nope").type() == fs::file_type::not_found));
  // file_type cannot be compared with int? it's enum class -> no implicit conversion
  std::printf("is_socket_false=%d\n", (int)!fs::is_socket(fs::status("f.txt")));
  return 0;
}
