// 13-file-time-type — std::filesystem::file_time_type (C++17-ONLY surface)
// [fs.class.file.time.type]: typedef duration<implementation-defined rep, implementation-defined ratio> file_time_type;
// A TrivialClock whose epoch is implementation-defined. Check clock/period/duration, arithmetic, last_write_time get/set,
// error_code overloads and round-trip through time_since_epoch.
#include <filesystem>
#include <chrono>
#include <fstream>
#include <cstdio>
#include <type_traits>
namespace fs = std::filesystem;
int main(){
  using FT = fs::file_time_type;
  using clk = FT::clock;
  // C++17 [fs.class.file.time.type]/1: file_time_type is TrivialClock (trivial is guaranteed via the Clock reqs:
  // no-throw destructible/copyable, rep arithmetic, period is ratio)
  static_assert(std::is_trivially_destructible<clk>::value, "clock trivial dtors");
  static_assert(noexcept(clk::now()), "now noexcept");
  static_assert(clk::is_steady || true, "");
  std::printf("period=%lld/%lld\n", (long long)clk::period::num, (long long)clk::period::den);
  std::printf("rep_is_int=%d dur=%d\n", (int)std::is_integral<FT::rep>::value, (int)std::is_same<FT, std::chrono::duration<FT::rep, FT::period>>::value);
  std::printf("minmax=%d\n", (int)(FT::max() > FT::min()));
  { std::ofstream o("f.txt"); o << "x"; }
  std::error_code ec;
  auto t = fs::last_write_time("f.txt", ec);
  std::printf("ec=%d\n", ec.value());
  auto t2 = t + std::chrono::seconds(1000);
  std::printf("arith=%d cmp=%d\n", (int)(t2 - t == std::chrono::seconds(1000)), (int)(t2 > t));
  fs::last_write_time("f.txt", t2, ec);
  auto t3 = fs::last_write_time("f.txt", ec);
  std::printf("set=%d ec=%d\n", (int)(std::chrono::duration_cast<std::chrono::seconds>(t3 - t).count() == 1000), ec.value());
  fs::last_write_time("f.txt", t, ec);
  // time_since_epoch and duration cast round-trip
  auto d = t.time_since_epoch();
  FT rebuilt(d);
  std::printf("roundtrip=%d\n", (int)(rebuilt == t));
  // error path
  std::error_code e2;
  auto bad = fs::last_write_time("nope_xyz", e2);
  std::printf("bad_ec=%d same_zero=%d\n", (int)(e2.value() != 0), (int)(bad == FT()));
  // set on nonexistent with ec
  std::error_code e3;
  fs::last_write_time("nope_xyz", t, e3);
  std::printf("set_bad=%d\n", (int)(e3.value() != 0));
  return 0;
}
