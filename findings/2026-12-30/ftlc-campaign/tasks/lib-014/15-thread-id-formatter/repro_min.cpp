// minimal repro
#include <format>
#include <thread>
#include <sstream>
#include <string>
#include <cstdio>
int main(){
  std::thread::id id{};
  std::ostringstream os; os << id;
  std::string a = std::format("{}", id);
  std::string b = std::format("{:>20}", id);
  std::string d = std::format("{:d}", id);
  printf("eq_lt=%d w20=%zu d=%zu\n", (int)(a == os.str()), b.size(), d.size()); }
