// P0218R1 / P0219R1 File system library std::filesystem
#include <filesystem>
#include <fstream>
#include <cstdio>
#include <string>
namespace fs = std::filesystem;
int main(int argc, char** argv){
  fs::path base = (argc > 1 ? argv[1] : "/tmp/ftlc-worker-YRuWY9/tmp") ;
  fs::path dir = base / "fs_case_dir";
  std::error_code ec;
  fs::remove_all(dir, ec);
  bool created = fs::create_directory(dir, ec);
  std::printf("created=%d ec=%d exists=%d\n", (int)created, ec.value(), (int)fs::exists(dir));
  fs::path f = dir / "a.txt";
  { std::ofstream o(f.string()); o << "hello"; }
  std::printf("size=%llu file=%d reg=%d\n", (unsigned long long)fs::file_size(f), (int)fs::is_regular_file(f), (int)fs::exists(f));
  fs::path n = fs::path("a/b/../c/./d.txt").lexically_normal();
  std::printf("norm=%s fn=%s stem=%s ext=%s\n", n.string().c_str(), f.filename().string().c_str(), f.stem().string().c_str(), f.extension().string().c_str());
  int cnt = 0; for (auto& e : fs::directory_iterator(dir)) { (void)e; ++cnt; }
  std::printf("entries=%d\n", cnt);
  fs::rename(f, dir/"b.txt", ec);
  std::printf("renamed ec=%d b=%d\n", ec.value(), (int)fs::exists(dir/"b.txt"));
  fs::copy_file(dir/"b.txt", dir/"c.txt", fs::copy_options::overwrite_existing, ec);
  std::printf("copied=%d ec=%d\n", (int)fs::exists(dir/"c.txt"), ec.value());
  fs::remove_all(dir, ec);
  std::printf("cleaned=%d\n", (int)!fs::exists(dir));
  return 0;
}
