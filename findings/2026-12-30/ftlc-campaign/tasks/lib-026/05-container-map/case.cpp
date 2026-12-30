#include <map>
#include <string>
#include <cstdio>
int main(){ std::map<std::string,int> m; m["a"]=1; m.insert({"b",2}); m.emplace("c",3); m.insert_or_assign("a",10);
  auto n = m.extract("b"); if(!n.empty()) n.key()="bb"; m.insert(std::move(n));
  std::printf("n=%zu:", m.size()); for(auto& kv: m) std::printf(" %s=%d", kv.first.c_str(), kv.second); std::printf("\n"); }
