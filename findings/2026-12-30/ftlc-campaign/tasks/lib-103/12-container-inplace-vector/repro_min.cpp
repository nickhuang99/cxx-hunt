#include <inplace_vector>
#include <cstdio>
#include <string>
int main(){ std::inplace_vector<std::string, 3> v;
  v.emplace_back("ab"); v.push_back("cde");
  printf("%zu %zu %s %d\n", v.size(), v.capacity(), v[1].c_str(), (int)v.empty());
  v.pop_back(); printf("%zu\n", v.size()); }
