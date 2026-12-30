// 01-path — std::filesystem::path (cppreference: filesystem/path.html; ISO [fs.class.path]; LWG 3657 hash)
// Thorough case: construction, decomposition, modification, lexically_normal/relative,
// iteration over components, comparison, generic/string round trip.
#include <filesystem>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdio>
namespace fs = std::filesystem;

static std::string join(std::vector<std::string> v){ std::sort(v.begin(), v.end()); std::string s; for (auto& x : v) { s += x; s += ","; } return s; }

int main(){
  fs::path p = "/a/b/../c/./d.tar.gz";
  std::printf("raw=%s\n", p.string().c_str());
  std::printf("norm=%s\n", p.lexically_normal().string().c_str());
  std::printf("parent=%s fn=%s stem=%s ext=%s\n", p.parent_path().string().c_str(),
              p.filename().string().c_str(), p.stem().string().c_str(), p.extension().string().c_str());
  std::printf("has_ext=%d has_root=%d has_rel=%d is_abs=%d\n",
              (int)p.has_extension(), (int)p.has_root_path(), (int)p.has_relative_path(), (int)p.is_absolute());
  std::printf("root=%s rootname=%s relpath=%s\n", p.root_path().string().c_str(),
              p.root_name().string().c_str(), (bool)p.has_root_directory() ? "dir" : "nodir");
  // operator/= and /= on path
  fs::path q = "base";
  q /= "x.txt";
  q.append("sub");
  q += ".bak";
  std::printf("q=%s\n", q.string().c_str());
  // replace_extension / replace_filename
  fs::path r = "dir/file.txt";
  r.replace_extension(".md");
  std::printf("repl=%s\n", r.string().c_str());
  fs::path rf = r;
  rf.replace_filename("other");
  std::printf("replfn=%s\n", rf.string().c_str());
  fs::path re = "a.b.c";
  re.replace_extension();
  std::printf("noext=%s\n", re.string().c_str());
  // component iteration
  std::vector<std::string> comps;
  for (const auto& c : fs::path("a/b//c/").relative_path()) comps.push_back(c.string());
  std::printf("comps=%s\n", join(comps).c_str());
  // comparison and concatenation
  std::printf("cmp=%d %d %d\n", (int)(fs::path("a/b") == fs::path("a/b")),
              (int)(fs::path("a/b") < fs::path("a/c")), (int)(fs::path("a/b") != fs::path("a/b/")));
  fs::path cat = fs::path("a") / fs::path("/abs");
  std::printf("slashabs=%s\n", cat.string().c_str());
  std::printf("slash=%s\n", (fs::path("a") / "b/").string().c_str());
  // lexically_relative / lexically_proximate
  std::printf("lexrel=%s\n", fs::path("/a/b/c").lexically_relative("/a").string().c_str());
  std::printf("lexrel_same=%s\n", fs::path("/a/b").lexically_relative("/a/b").string().c_str());
  std::printf("lexrel_none=%s\n", fs::path("/x/y").lexically_relative("/a/b").string().c_str());
  std::printf("lexprox=%s\n", fs::path("/x/y").lexically_proximate("/a/b").string().c_str());
  // generic_string and native
  std::printf("generic=%s native_is_same=%d\n", fs::path("a\\b/c").generic_string().c_str(),
              (int)(fs::path("a/b").native() == "a/b"));
  // empty path
  fs::path e;
  std::printf("empty=%d emptysize=%d emptyfn=%d\n", (int)e.empty(), (int)e.string().size(), (int)e.filename().string().size());
  // try_emplace-ish: assign from string_view
  std::string sv = "/x/./y/../z";
  fs::path fromsv(sv);
  std::printf("svnorm=%s\n", fromsv.lexically_normal().string().c_str());
  // size() and compare()
  std::printf("cmpfn=%d\n", (int)(fs::path("a/b/c").compare("a/b") > 0));
  // C++17 deprecated: path::operator= from string etc. fine.
  return 0;
}
