// todo: extract TODO/FIXME/HACK/XXX comments from C++ files into TSV (file, line, tag, text)
#include <cstdio>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>
#include <algorithm>

struct Hit { std::string file; int line; std::string tag; std::string text; };

static bool is_tag(std::string_view w, std::string_view& tag) {
  for (auto t : {"TODO", "FIXME", "HACK", "XXX"})
    if (w == t) { tag = t; return true; }
  return false;
}

int main(int argc, char** argv) {
  bool counts = false;
  std::vector<std::string> files;
  for (int i = 1; i < argc; ++i) {
    std::string_view a = argv[i];
    if (a == "-h" || a == "--help") { std::fprintf(stderr, "usage: %s [--counts] FILE...\n", argv[0]); return 0; }
    if (a == "--counts") { counts = true; continue; }
    if (!a.empty() && a[0] == '-') { std::fprintf(stderr, "unknown option %.*s\n", (int)a.size(), a.data()); return 2; }
    files.emplace_back(a);
  }
  if (files.empty()) { std::fprintf(stderr, "usage: %s [--counts] FILE...\n", argv[0]); return 2; }
  std::vector<Hit> hits;
  long total_lines = 0;
  for (auto& f : files) {
    FILE* fp = std::fopen(f.c_str(), "rb");
    if (!fp) { std::fprintf(stderr, "cannot open %s\n", f.c_str()); return 1; }
    char buf[4096]; int ln = 0;
    while (std::fgets(buf, sizeof buf, fp)) {
      ++ln; ++total_lines;
      std::string_view s(buf);
      // find comment start
      size_t pos = s.find("//");
      size_t bp = s.find("/*");
      if (bp != std::string_view::npos && (pos == std::string_view::npos || bp < pos)) pos = bp;
      if (pos == std::string_view::npos) continue;
      std::string_view body = s.substr(pos + 2);
      // skip spaces
      size_t k = 0; while (k < body.size() && (body[k]==' '||body[k]=='\t')) ++k;
      if (k < body.size() && body[k]=='*') { ++k; while (k < body.size() && (body[k]==' '||body[k]=='\t')) ++k; }
      size_t e = k; while (e < body.size() && ((body[e]>='A'&&body[e]<='Z')||(body[e]>='a'&&body[e]<='z'))) ++e;
      std::string_view tag;
      if (e == k || !is_tag(body.substr(k, e-k), tag)) continue;
      size_t rest = e;
      if (rest < body.size() && body[rest] == ':') ++rest;
      while (rest < body.size() && (body[rest]==' '||body[rest]=='\t')) ++rest;
      std::string text(body.substr(rest));
      while (!text.empty() && (text.back()=='\n'||text.back()=='\r'||text.back()==' ')) text.pop_back();
      hits.push_back({f, ln, std::string(tag), text});
    }
    std::fclose(fp);
  }
  if (counts) {
    std::printf("files=%zu lines=%ld hits=%zu\n", files.size(), total_lines, hits.size());
    for (auto t : {"TODO", "FIXME", "HACK", "XXX"}) {
      int n = 0; for (auto& h : hits) if (h.tag == t) ++n;
      std::printf("%s=%d\n", t, n);
    }
    return 0;
  }
  std::printf("file\tline\ttag\ttext\n");
  for (auto& h : hits) std::printf("%s\t%d\t%s\t%s\n", h.file.c_str(), h.line, h.tag.c_str(), h.text.c_str());
  return 0;
}
