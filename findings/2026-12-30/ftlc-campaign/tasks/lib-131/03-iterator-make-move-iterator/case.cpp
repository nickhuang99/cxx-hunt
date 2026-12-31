#include <iterator>
#include <string>
#include <vector>
#include <cstdio>
int main(){ std::vector<std::string> v{"abc","de"}; std::vector<std::string> out;
  auto mi = std::make_move_iterator(v.begin()); mi += 1;
  out.emplace_back(*mi);
  std::printf("out=[%s] src=[%s] empty=%d\n", out[0].c_str(), v[1].c_str(), (int)v[1].empty()); }
