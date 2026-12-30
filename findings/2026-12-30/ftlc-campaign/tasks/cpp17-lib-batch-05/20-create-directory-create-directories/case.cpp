// 20-create-directory-create-directories — std::filesystem::create_directory / create_directories
#include <filesystem>
#include <fstream>
#include <cstdio>
namespace fs = std::filesystem;
int main(){
  std::error_code ec;
  // create_directory returns true when created, false when already existed
  bool a = fs::create_directory("d1", ec);
  bool b = fs::create_directory("d1", ec);
  std::printf("a=%d b=%d ec=%d isdir=%d\n", (int)a, (int)b, ec.value(), (int)fs::is_directory("d1"));
  // nested create_directory fails (parent missing)
  std::error_code e2;
  bool c = fs::create_directory("x/y/z", e2);
  std::printf("nested=%d ec=%d\n", (int)c, (int)(e2.value() != 0));
  // create_directories makes all parents and returns true if any created
  std::error_code e3;
  bool d = fs::create_directories("x/y/z", e3);
  bool d2 = fs::create_directories("x/y/z", e3);
  std::printf("parents=%d again=%d ec=%d isdir=%d\n", (int)d, (int)d2, e3.value(), (int)fs::is_directory("x/y/z"));
  // create_directory on existing regular file -> error
  { std::ofstream o("afile"); o << "x"; }
  std::error_code e4;
  bool e = fs::create_directory("afile", e4);
  std::printf("onfile=%d ec=%d\n", (int)e, (int)(e4.value() != 0));
  // create_directories where a component is an existing file -> error
  std::error_code e5;
  bool f = fs::create_directories("afile/sub", e5);
  std::printf("throughfile=%d ec=%d\n", (int)f, (int)(e5.value() != 0));
  // create_directory with attributes copied from existing dir (the overload)
  std::error_code e6;
  bool g = fs::create_directory("d2", fs::path("d1"), e6);
  std::printf("attrs=%d ec=%d isdir=%d\n", (int)g, e6.value(), (int)fs::is_directory("d2"));
  // empty path -> error
  std::error_code e7;
  bool h = fs::create_directory("", e7);
  std::printf("empty=%d ec=%d\n", (int)h, (int)(e7.value() != 0));
  return 0;
}
