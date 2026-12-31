#include <string>
#include <map>
#include <cstdio>
int f(std::string s){ return (int)s.size(); }
int main(){
  std::string a = "hello world hello world";
  for (int i=0;i<3;++i) a = a + a;
  int n = 0;
  std::map<std::string,int> m; m["k"] = 1;
  if (m.find("k") != m.end()) n += m.find("k")->second;
  std::printf("%d %d\n", f(a), n);
  return 0;
}
