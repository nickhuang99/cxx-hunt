#include <format>
#include <thread>
#include <sstream>
#include <string>
#include <cstdio>
int main(){
  std::thread::id id{};
  std::thread t([&]{ id = std::this_thread::get_id(); });
  t.join();
  std::ostringstream os; os << id;
  std::string a = std::format("{}", id);
  std::string p = std::format("{:=^30}", id);
  std::string e = std::format("{:=<30}", id);
  printf("eq_lt=%d nz=%d w30=%d fill=%d\n", (int)(a == os.str()), (int)!a.empty(), (int)(p.size() == 30), (int)(e.size() == 30)); }
