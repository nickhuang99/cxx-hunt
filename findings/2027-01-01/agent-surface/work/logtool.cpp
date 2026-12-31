// agent tool: summarize a log file (counts levels, top errors) -- single binary, no deps.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>
#include <map>
#include <algorithm>

static void usage(const char* prog) {
  std::fprintf(stderr, "usage: %s [--top N] [--level L] FILE\n", prog);
}

int main(int argc, char** argv) {
  int top = 5;
  std::string only_level;
  std::vector<std::string> files;
  for (int i = 1; i < argc; ++i) {
    std::string_view a = argv[i];
    if (a == "-h" || a == "--help") { usage(argv[0]); return 0; }
    if (a == "--top" && i + 1 < argc) { top = std::atoi(argv[++i]); continue; }
    if (a == "--level" && i + 1 < argc) { only_level = argv[++i]; continue; }
    if (!a.empty() && a[0] == '-') { std::fprintf(stderr, "unknown option %s\n", argv[i]); return 2; }
    files.emplace_back(a);
  }
  if (files.empty()) { usage(argv[0]); return 2; }
  std::map<std::string, int> counts;
  std::vector<std::string> lines;
  long total = 0;
  for (auto& f : files) {
    FILE* fp = std::fopen(f.c_str(), "rb");
    if (!fp) { std::fprintf(stderr, "cannot open %s\n", f.c_str()); return 1; }
    char buf[4096];
    while (std::fgets(buf, sizeof buf, fp)) {
      ++total;
      std::string line(buf);
      while (!line.empty() && (line.back() == '\n' || line.back() == '\r')) line.pop_back();
      std::string level = "OTHER";
      for (const char* lv : {"ERROR", "WARN", "INFO", "DEBUG"})
        if (line.find(lv) != std::string::npos) { level = lv; break; }
      counts[level]++;
      if (only_level.empty() || level == only_level) {
        // normalize: strip timestamp prefix up to ']'
        auto p = line.find("] ");
        std::string msg = p == std::string::npos ? line : line.substr(p + 2);
        if (level == "ERROR") lines.push_back(msg);
      }
    }
    std::fclose(fp);
  }
  std::printf("files=%zu lines=%ld\n", files.size(), total);
  for (auto& [k, v] : counts) std::printf("%s=%d\n", k.c_str(), v);
  std::sort(lines.begin(), lines.end());
  std::vector<std::pair<std::string,int>> tops;
  for (size_t i = 0; i < lines.size();) {
    size_t j = i; while (j < lines.size() && lines[j] == lines[i]) ++j;
    tops.emplace_back(lines[i], (int)(j - i)); i = j;
  }
  std::sort(tops.begin(), tops.end(), [](auto& a, auto& b){ return a.second > b.second; });
  int shown = 0;
  for (auto& [m, c] : tops) { if (shown++ >= top) break; std::printf("%5d  %s\n", c, m.c_str()); }
  return 0;
}
