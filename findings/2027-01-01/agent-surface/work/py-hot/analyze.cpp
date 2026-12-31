// C++ hot-path port of analyze.py: per-level counts, top paths, fnv checksum over (level,path).
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>
#include <algorithm>

struct SvHash {
  size_t operator()(std::string_view s) const noexcept {
    uint64_t h = 1469598103934665603ULL;
    for (unsigned char c : s) h = (h ^ c) * 1099511628211ULL;
    return (size_t)h;
  }
};

int main(int argc, char** argv) {
  if (argc < 2) { std::fprintf(stderr, "usage: %s FILE\n", argv[0]); return 2; }
  FILE* f = std::fopen(argv[1], "rb");
  if (!f) { std::fprintf(stderr, "cannot open %s\n", argv[1]); return 1; }
  std::string data;
  std::fseek(f, 0, SEEK_END); long n = std::ftell(f); std::fseek(f, 0, SEEK_SET);
  data.resize((size_t)n);
  size_t got = std::fread(data.data(), 1, (size_t)n, f); data.resize(got);
  std::fclose(f);
  // single pass over lines, no allocations in the loop
  std::unordered_map<std::string_view, long> levels, paths;
  std::unordered_map<std::string_view, std::unordered_map<std::string_view, long>> pairs;
  long total = 0;
  size_t pos = 0;
  while (pos < data.size()) {
    size_t eol = data.find('\n', pos);
    if (eol == std::string::npos) eol = data.size();
    std::string_view line(data.data() + pos, eol - pos);
    pos = eol + 1;
    ++total;
    size_t lb = line.find('['), rb = lb == std::string_view::npos ? lb : line.find(']', lb);
    if (lb == std::string_view::npos || rb == std::string_view::npos) continue;
    std::string_view lv = line.substr(lb + 1, rb - lb - 1);
    size_t pi = line.find("path=");
    std::string_view p = pi == std::string_view::npos ? std::string_view() : line.substr(pi + 5);
    while (!p.empty() && (p.back() == '\r' || p.back() == ' ' || p.back() == '\t')) p.remove_suffix(1);
    levels[lv]++; paths[p]++; pairs[lv][p]++;
  }
  std::printf("lines=%ld\n", total);
  std::vector<std::pair<std::string_view, long>> lv(levels.begin(), levels.end());
  std::sort(lv.begin(), lv.end());
  for (auto& [k, v] : lv) std::printf("level %.*s %ld\n", (int)k.size(), k.data(), v);
  std::printf("distinct_paths=%zu\n", paths.size());
  std::vector<std::pair<std::string_view, long>> pv(paths.begin(), paths.end());
  std::sort(pv.begin(), pv.end(), [](auto& a, auto& b){ if (a.second != b.second) return a.second > b.second; return a.first < b.first; });
  for (size_t i = 0; i < pv.size() && i < 5; ++i) std::printf("path %ld %.*s\n", pv[i].second, (int)pv[i].first.size(), pv[i].first.data());
  // deterministic iteration order for the FNV (match python's pairs.items() order is NOT guaranteed;
  // python's Counter preserves insertion order, so walk lines in order would be needed — instead
  // sort pairs by (lv, path) for a reproducible hash on both sides below.)
  uint64_t h = 1469598103934665603ULL;
  std::vector<std::pair<std::string, std::string>> keys;
  for (auto& [k, m] : pairs) for (auto& [p, c] : m) keys.emplace_back(std::string(k), std::string(p));
  std::sort(keys.begin(), keys.end());
  for (auto& [k, p] : keys) {
    long c = pairs[std::string_view(k)][std::string_view(p)];
    std::string s = k + p;
    for (unsigned char ch : s) h = (h ^ ch) * 1099511628211ULL;
    h = (h ^ (uint64_t)c) * 1099511628211ULL;
  }
  std::printf("fnv=%016llx\n", (unsigned long long)h);
  return 0;
}
