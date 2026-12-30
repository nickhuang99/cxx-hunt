// 02-filesystem-error — std::filesystem::filesystem_error
// C++17 [fs.class.filesystem.error] constructors: (what_arg, ec), (what_arg, p1, ec), (what_arg, p1, p2, ec), copy ctor.
// Check code()/path1()/path2()/what(), std::system_error base, throwing overloads of fs functions, ec-overload no throw.
#include <filesystem>
#include <system_error>
#include <cstdio>
#include <string>
namespace fs = std::filesystem;
int main(){
  std::error_code ec = std::make_error_code(std::errc::no_such_file_or_directory);
  // (1) what_arg + ec : both paths are empty
  fs::filesystem_error fe1("ctx1", ec);
  std::printf("c1 code=%d p1empty=%d p2empty=%d what=%d\n", (int)(fe1.code() == ec),
              (int)fe1.path1().empty(), (int)fe1.path2().empty(),
              (int)(fe1.what() != nullptr && fe1.what()[0] != 0));
  // (2) what_arg + p1 + ec : path2 empty
  fs::filesystem_error fe2("ctx2", fs::path("only"), ec);
  std::printf("c2 p1=%s p2empty=%d code=%d\n", fe2.path1().string().c_str(),
              (int)fe2.path2().empty(), (int)(fe2.code() == ec));
  // (3) what_arg + p1 + p2 + ec
  fs::filesystem_error fe3("ctx3", fs::path("p1"), fs::path("p2"), ec);
  std::printf("c3 p1=%s p2=%s code=%d\n", fe3.path1().string().c_str(),
              fe3.path2().string().c_str(), (int)(fe3.code() == ec));
  // (4) copy ctor: what() equal (noexcept-ness checked separately in probe_noexcept.cpp)
  fs::filesystem_error fe4(fe3);
  std::printf("c4 equal_what=%d p1=%s\n", (int)(std::string(fe4.what()) == std::string(fe3.what())),
              fe4.path1().string().c_str());
  // derived from std::system_error / std::exception
  const std::system_error& se = fe3;
  std::printf("syserr=%d\n", (int)(se.code() == ec));
  try { throw fe3; } catch (const std::exception& ex) { std::printf("caught=%d\n", (int)(ex.what()[0] != 0)); }
  // throwing overloads: what path1 is carried
  try {
    (void)fs::file_size("no_such_file_xyz_12345");
  } catch (const fs::filesystem_error& e) {
    std::printf("file_size_throws=%d code_nonzero=%d p1=%s p2empty=%d\n",
                (int)true, (int)(e.code().value() != 0), e.path1().string().c_str(),
                (int)e.path2().empty());
  }
  try {
    fs::copy_file("no_such_a_xyz_12345", "no_such_b_xyz_12345");
  } catch (const fs::filesystem_error& e) {
    std::printf("copy_throws=%d code_nonzero=%d p1=%s p2=%s\n",
                (int)true, (int)(e.code().value() != 0), e.path1().string().c_str(),
                e.path2().string().c_str());
  }
  // error_code overload does not throw and does not touch the exception path
  std::error_code ec2;
  auto sz = fs::file_size("no_such_file_xyz_12345", ec2);
  std::printf("ec_overload=%d sz=%llu\n", (int)(ec2.value() != 0), (unsigned long long)sz);
  // code() keeps the errc value
  std::error_code e3 = std::make_error_code(std::errc::permission_denied);
  fs::filesystem_error fe5("perm", fs::path("z"), e3);
  std::printf("fe5=%d\n", (int)(fe5.code() == e3));
  return 0;
}
