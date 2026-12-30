#include <set>
#include <string>
#include <cstdio>
int main(){ std::set<std::string> s{"beta","alpha","gamma"};
  auto hit = s.find("beta"); auto miss = s.find("delta");
  std::printf("hit=%d len=%zu miss=%d dist=%ld\n", hit!=s.end(), hit!=s.end()?hit->size():0, miss==s.end(), (long)std::distance(s.begin(), hit));
  std::set<std::string, std::less<>> t{"abc","xyz"};
  auto th = t.find("xyz"); std::printf("transparent=%d\n", th!=t.end()); }
