STD = "c++26"
FEATURES = [
 dict(slug="01-copyable-function-operator-eq", feature="std::copyable_function::operator==", paper="P2548R6", page="utility/functional/copyable_function/operator==",
      code=r'''#include <functional>
#include <cstdio>
int main(){ std::copyable_function<int()> a, b;
  printf("%d %d\n", (int)(a == nullptr), (int)(a == b)); }'''),
 dict(slug="02-reference-wrapper-operator-call", feature="std::reference_wrapper::operator() (C++26)", paper="P2944R3", page="utility/functional/reference_wrapper/operator()",
      code=r'''#include <functional>
#include <cstdio>
int add(int a, int b){ return a + b; }
int main(){ auto r = std::ref(add); printf("%d\n", r(2, 3)); }'''),
 dict(slug="03-filesystem-path-formatter", feature="std::formatter<std::filesystem::path>", paper="P2845R8", page="filesystem/path/formatter",
      code=r'''#include <filesystem>
#include <format>
#include <cstdio>
int main(){ auto s = std::format("{}", std::filesystem::path("/tmp/a.txt"));
  printf("[%s]\n", s.c_str()); }'''),
 dict(slug="04-shared-ptr-owner-hash", feature="std::owner_hash (shared_ptr)", paper="P1901R2", page="memory/shared_ptr/owner_hash",
      code=r'''#include <memory>
#include <cstdio>
int main(){ std::shared_ptr<int> p = std::make_shared<int>(1);
  std::owner_hash h; std::owner_equal e;
  printf("%d\n", (int)(h(p) == h(p)) + (int)e(p, p)); }'''),
 dict(slug="05-weak-ptr-owner-hash", feature="std::owner_hash (weak_ptr)", paper="P1901R2", page="memory/weak_ptr/owner_hash",
      code=r'''#include <memory>
#include <cstdio>
int main(){ std::shared_ptr<int> p = std::make_shared<int>(1);
  std::weak_ptr<int> w = p;
  std::owner_hash h;
  printf("%d\n", (int)(h(w) == h(p))); }'''),
 dict(slug="06-shared-ptr-owner-hash-2", feature="std::owner_hash (shared_ptr, 2nd form)", paper="P1901R2", page="memory/shared_ptr/owner_hash",
      code=r'''#include <memory>
#include <unordered_set>
#include <cstdio>
int main(){ auto *raw = new int(3);
  std::shared_ptr<int> a(raw), b(raw);
  std::unordered_set<std::shared_ptr<int>, std::owner_hash, std::owner_equal> s;
  s.insert(a); s.insert(b);
  printf("n=%zu\n", s.size());
  delete raw; }'''),
 dict(slug="07-shared-ptr-owner-equal", feature="std::owner_equal (shared_ptr)", paper="P1901R2", page="memory/shared_ptr/owner_equal",
      code=r'''#include <memory>
#include <cstdio>
int main(){ auto p = std::make_shared<int>(1), q = p;
  std::owner_equal eq;
  printf("%d\n", (int)eq(p, q)); }'''),
 dict(slug="08-shared-ptr-owner-equal-2", feature="std::owner_equal (distinct owners)", paper="P1901R2", page="memory/shared_ptr/owner_equal",
      code=r'''#include <memory>
#include <cstdio>
int main(){ auto p = std::make_shared<int>(1), q = std::make_shared<int>(1);
  std::owner_equal eq;
  printf("%d\n", (int)eq(p, q)); }'''),
 dict(slug="09-weak-ptr-owner-hash-2", feature="std::owner_hash (weak_ptr, expired)", paper="P1901R2", page="memory/weak_ptr/owner_hash",
      code=r'''#include <memory>
#include <cstdio>
int main(){ std::weak_ptr<int> w;
  { auto p = std::make_shared<int>(2); w = p; }
  std::owner_hash h; printf("%d\n", (int)(h(w) == h(std::weak_ptr<int>{}))); }'''),
 dict(slug="10-weak-ptr-owner-equal", feature="std::owner_equal (weak_ptr)", paper="P1901R2", page="memory/weak_ptr/owner_equal",
      code=r'''#include <memory>
#include <cstdio>
int main(){ auto p = std::make_shared<int>(3); std::weak_ptr<int> w = p;
  printf("%d\n", (int)std::owner_equal{}(w, p)); }'''),
 dict(slug="11-weak-ptr-owner-equal-2", feature="std::owner_equal (weak_ptr vs empty)", paper="P1901R2", page="memory/weak_ptr/owner_equal",
      code=r'''#include <memory>
#include <cstdio>
int main(){ std::weak_ptr<int> w;
  printf("%d\n", (int)std::owner_equal{}(w, std::weak_ptr<int>{})); }'''),
 dict(slug="12-weak-ptr-owner-before", feature="std::owner_before (weak_ptr)", paper="P1901R2", page="memory/weak_ptr/owner_before",
      code=r'''#include <memory>
#include <cstdio>
int main(){ auto p = std::make_shared<int>(1); std::weak_ptr<int> w = p;
  printf("%d\n", (int)(w.owner_before(p) == p.owner_before(w))); }'''),
 dict(slug="13-shared-ptr-owner-before", feature="std::owner_before (shared_ptr)", paper="P1901R2", page="memory/shared_ptr/owner_before",
      code=r'''#include <memory>
#include <cstdio>
int main(){ auto p = std::make_shared<int>(1), q = std::make_shared<int>(2);
  printf("%d\n", (int)(p.owner_before(p) == false) + (int)(p.owner_before(q) || q.owner_before(p))); }'''),
 dict(slug="14-filesystem-path-formatter-2", feature="std::formatter<std::filesystem::path> (spec)", paper="P2845R8", page="filesystem/path/formatter",
      code=r'''#include <filesystem>
#include <format>
#include <cstdio>
int main(){ auto s = std::format("{:?}", std::filesystem::path("a b"));
  printf("[%s]\n", s.c_str()); }'''),
 dict(slug="15-filesystem-path-hash", feature="std::hash<std::filesystem::path>", paper="N/A (C++17)", page="filesystem/path/hash",
      code=r'''#include <filesystem>
#include <cstdio>
int main(){ std::filesystem::path p("x/y");
  std::hash<std::filesystem::path> h;
  printf("%d\n", (int)(h(p) == h(p))); }'''),
 dict(slug="16-locale-encoding-2", feature="std::locale::encoding (2nd)", paper="P1885R12", page="locale/locale/encoding",
      code=r'''#include <locale>
#include <cstdio>
int main(){ std::locale l("C"); auto e = l.encoding();
  printf("%d %s\n", (int)e.mib(), e.name()); }'''),
 dict(slug="17-locale-name", feature="std::locale::name", paper="N/A (C++98)", page="locale/locale/name",
      code=r'''#include <locale>
#include <cstdio>
int main(){ std::locale l("C"); printf("[%s]\n", l.name().c_str()); }'''),
 dict(slug="18-ranges-take-while-view", feature="std::ranges::take_while_view", paper="P2415R2", page="ranges/take_while_view",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,10,4};
  auto t = v | std::views::take_while([](int x){ return x < 5; });
  int s = 0; for (int x : t) s += x;
  printf("%d\n", s); }'''),
 dict(slug="19-inplace-vector-ctor", feature="std::inplace_vector constructor", paper="P0843R14", page="container/inplace_vector/inplace_vector",
      code=r'''#include <inplace_vector>
#include <cstdio>
int main(){ std::inplace_vector<int, 4> v{1,2,3};
  printf("%zu %zu %d\n", v.size(), v.capacity(), v[2]); }'''),
 dict(slug="20-concat-view-iterator-operator-cmp", feature="std::ranges::concat_view::iterator operator==/<=>", paper="P2542R8", page="ranges/concat_view/iterator/operator_cmp",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2}, b{3};
  std::ranges::concat_view v(a, b);
  auto i = v.begin(), j = v.begin();
  printf("%d %d\n", (int)(i == j), (int)(i != v.end())); }'''),
]
