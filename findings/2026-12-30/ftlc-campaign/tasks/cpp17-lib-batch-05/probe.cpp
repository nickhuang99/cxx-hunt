#include <filesystem>
#include <cstdio>
#include <chrono>
#include <string>
#include <system_error>
namespace fs = std::filesystem;
int main(){
  std::error_code ec;
  fs::create_directories("d/sub", ec);
  { FILE* f = std::fopen("d/f.txt","w"); std::fputs("hi", f); std::fclose(f); }
  fs::create_symlink("f.txt", "d/s", ec);
  std::printf("symlink create ec=%d islink=%d\n", ec.value(), (int)fs::is_symlink("d/s"));
  ec.clear();
  auto rl = fs::read_symlink("d/s", ec);
  std::printf("read_symlink=%s ec=%d\n", rl.string().c_str(), ec.value());
  auto t = fs::last_write_time("d/f.txt", ec);
  std::printf("lwt ec=%d period=%d/%d\n", ec.value(), fs::file_time_type::period::num, fs::file_time_type::period::den);
  fs::last_write_time("d/f.txt", t - std::chrono::seconds(100), ec);
  auto t2 = fs::last_write_time("d/f.txt", ec);
  std::printf("diffsec=%lld\n", (long long)std::chrono::duration_cast<std::chrono::seconds>(t2 - t).count());
  fs::last_write_time("d/f.txt", t, ec);
  std::printf("roundtrip=%d\n", (int)(fs::last_write_time("d/f.txt", ec) == t));
  auto p = fs::canonical("d/s", ec);
  std::printf("canon ec=%d abs=%d eq=%d\n", ec.value(), (int)p.is_absolute(), (int)fs::equivalent(p, fs::current_path()/"d/f.txt", ec));
  auto w = fs::weakly_canonical("d/nope/x.txt", ec);
  std::printf("weak ec=%d abs=%d tail=%s\n", ec.value(), (int)w.is_absolute(), w.filename().string().c_str());
  auto r = fs::relative(fs::current_path()/"d/f.txt", fs::current_path(), ec);
  std::printf("rel=%s ec=%d\n", r.string().c_str(), ec.value());
  auto pr = fs::proximate(fs::current_path()/"d/nope.txt", fs::current_path(), ec);
  std::printf("prox=%s ec=%d\n", pr.string().c_str(), ec.value());
  fs::permissions("d/f.txt", fs::perms::owner_exec, fs::perm_options::add, ec);
  auto st = fs::status("d/f.txt");
  std::printf("perm add ec=%d has_exe=%d alladd=%d\n", ec.value(), (int)((st.permissions() & fs::perms::owner_exec)!=fs::perms::none), (int)(fs::perms::all == (fs::perms::owner_all|fs::perms::group_all|fs::perms::others_all)));
  std::printf("abs_isabs=%d dotdot=%d\n", (int)fs::absolute("a/../b").is_absolute(), (int)(fs::absolute("a/../b").string().find("..")!=std::string::npos));
  auto sp = fs::space(".", ec);
  std::printf("space ec=%d cap=%d freele=%d availle=%d\n", ec.value(), (int)(sp.capacity>0), (int)(sp.free<=sp.capacity), (int)(sp.available<=sp.free));
  try { fs::directory_iterator it("nope/xyz"); } catch (const fs::filesystem_error& fe) { std::printf("fe code=%d nonempty=%d\n", fe.code().value()!=0, (int)!fe.path1().empty()); }
  std::printf("ftype_size=%d\n", (int)sizeof(fs::file_type));
  return 0;
}
