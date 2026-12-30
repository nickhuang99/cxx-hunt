// P2693R1 Formatting std::thread::id and std::stacktrace
#include <format>
#include <thread>
#include <sstream>
#include <cstdio>
int main(){
  std::thread::id id = std::this_thread::get_id();
  std::string f = std::format("{}", id);
  std::ostringstream os; os << id;
  printf("fmt_nonempty=%d eq_ostream=%d\n", (int)!f.empty(), (int)(f == os.str()));
  return 0;
}
