#include <cstdio>
#include <string>
#include <string_view>
#include <vector>
#include <map>
#include <algorithm>
struct Cfg { std::string_view name; int top; std::string_view level; };
constexpr Cfg cfg = __load("cfg.toml");
int main(int argc, char** argv){
  if (argc < 2) { std::fprintf(stderr, "usage: %s FILE...\n", argv[0]); return 2; }
  std::map<std::string,int> cnt; std::vector<std::string> errs; long total = 0;
  for (int i = 1; i < argc; ++i) {
    FILE* fp = std::fopen(argv[i], "rb"); if (!fp) { std::fprintf(stderr, "cannot open %s\n", argv[i]); return 1; }
    char buf[4096];
    while (std::fgets(buf, sizeof buf, fp)) { ++total; std::string l(buf); while (!l.empty() && (l.back()=='\n'||l.back()=='\r')) l.pop_back();
      std::string lv = "OTHER"; for (const char* k : {"ERROR","WARN","INFO","DEBUG"}) if (l.find(k)!=std::string::npos) { lv = k; break; }
      cnt[lv]++; if (lv == cfg.level) { auto p = l.find("] "); errs.push_back(p==std::string::npos?l:l.substr(p+2)); } }
    std::fclose(fp);
  }
  std::printf("%s: lines=%ld\n", std::string(cfg.name).c_str(), total);
  for (auto& [k,v] : cnt) std::printf("  %s=%d\n", k.c_str(), v);
  std::sort(errs.begin(), errs.end());
  std::vector<std::pair<std::string,int>> tops;
  for (size_t i=0;i<errs.size();) { size_t j=i; while (j<errs.size()&&errs[j]==errs[i]) ++j; tops.emplace_back(errs[i], (int)(j-i)); i=j; }
  std::sort(tops.begin(), tops.end(), [](auto&a,auto&b){return a.second>b.second;});
  for (int n=0; n<cfg.top && n<(int)tops.size(); ++n) std::printf("  %5d  %s\n", tops[n].second, tops[n].first.c_str());
  return 0;
}
