#include <string>
#include <vector>
#include <map>
#include <cstdio>
struct Big { char data[128]; };
Big make(){ Big b{}; return b; }
int main(){
  std::vector<Big> v;
  for (int i=0;i<4;++i) v.push_back(make());
  std::map<std::string,int> m; m["a"]=1;
  if (m.find("a") != m.end()) std::printf("%d\n", m.at("a"));
  std::string s; for (int i=0;i<5;++i) s += "xxxxxxxx";
  std::printf("%zu %zu\n", v.size(), s.size());
  return 0;
}
