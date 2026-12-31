#include <iterator>
#include <string>
#include <vector>
#include <cstdio>
int main(){ std::vector<std::string> v{"xy","zz"}; std::counted_iterator<std::vector<std::string>::iterator> it{v.begin(), 2};
  std::string s = std::ranges::iter_move(it);
  std::printf("moved=[%s] src=[%s] cnt=%ld\n", s.c_str(), v[0].c_str(), (long)it.count()); }
