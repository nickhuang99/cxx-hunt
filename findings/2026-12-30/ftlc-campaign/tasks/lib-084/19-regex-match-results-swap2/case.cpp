// regex/match results/swap2 — std::swap(std::match_results) (C++11 [re.results.swap])
#include <regex>
#include <string>
#include <cstdio>
#include <utility>
int main(){
  std::smatch m1, m2;
  std::string s="abc123";
  std::regex_search(s, m1, std::regex("[0-9]+"));
  std::printf("m1=%s m2_ready=%d\n", m1.str().c_str(), (int)m2.ready());
  std::swap(m1,m2);
  std::printf("swapped=%s ready=%d\n", m2.str().c_str(), (int)m1.ready());
  using std::swap; swap(m1,m2);
  std::printf("back=%s\n", m1.str().c_str());
  return 0;
}
