STD = "c++26"
FEATURES = [
 dict(slug="01-execution-header", feature="<execution> header (senders)", paper="P2300R10/P3396R0", page="header/execution",
      code=r'''#include <execution>
#include <cstdio>
int main(){ std::execution::scheduler auto* p = nullptr; (void)p; printf("ok\n"); }''',
      note=""),
 dict(slug="02-execution-scheduler", feature="std::execution::scheduler concept", paper="P2300R10", page="execution/scheduler",
      code=r'''#include <execution>
#include <cstdio>
template <class S> concept is_sched = std::execution::scheduler<S>;
struct Never {};
int main(){ printf("never=%d\n", (int)is_sched<Never>); }'''),
 dict(slug="03-execution-just", feature="std::execution::just", paper="P2300R10", page="execution/just",
      code=r'''#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::just(41, 42); (void)s; printf("ok\n"); }'''),
 dict(slug="04-execution-just-error", feature="std::execution::just_error", paper="P2300R10", page="execution/just_error",
      code=r'''#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::just_error(7); (void)s; printf("ok\n"); }'''),
 dict(slug="05-execution-read-env", feature="std::execution::read_env", paper="P2300R10", page="execution/read_env",
      code=r'''#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::read_env(std::execution::get_scheduler); (void)s; printf("ok\n"); }'''),
 dict(slug="06-execution-schedule", feature="std::execution::schedule", paper="P2300R10", page="execution/schedule",
      code=r'''#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::schedule(std::execution::inline_scheduler{}); (void)s; printf("ok\n"); }'''),
 dict(slug="07-execution-on", feature="std::execution::on", paper="P2300R10", page="execution/on",
      code=r'''#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::on(std::execution::inline_scheduler{}, std::execution::just(1)); (void)s; printf("ok\n"); }'''),
 dict(slug="08-execution-then", feature="std::execution::then", paper="P2300R10", page="execution/then",
      code=r'''#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::then(std::execution::just(1), [](int x){ return x + 1; }); (void)s; printf("ok\n"); }'''),
 dict(slug="09-execution-upon-error", feature="std::execution::upon_error", paper="P2300R10", page="execution/upon_error",
      code=r'''#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::upon_error(std::execution::just_error(2), [](int e){ printf("e=%d\n", e); }); (void)s; printf("ok\n"); }'''),
 dict(slug="10-execution-upon-stopped", feature="std::execution::upon_stopped", paper="P2300R10", page="execution/upon_stopped",
      code=r'''#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::upon_stopped(std::execution::just(), []{ printf("stopped\n"); }); (void)s; printf("ok\n"); }'''),
 dict(slug="11-execution-let-value", feature="std::execution::let_value", paper="P2300R10", page="execution/let_value",
      code=r'''#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::let_value(std::execution::just(3), [](int x){ return std::execution::just(x*2); }); (void)s; printf("ok\n"); }'''),
 dict(slug="12-execution-let-error", feature="std::execution::let_error", paper="P2300R10", page="execution/let_error",
      code=r'''#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::let_error(std::execution::just_error(3), [](int e){ return std::execution::just(e); }); (void)s; printf("ok\n"); }'''),
 dict(slug="13-execution-let-stopped", feature="std::execution::let_stopped", paper="P2300R10", page="execution/let_stopped",
      code=r'''#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::let_stopped(std::execution::just(), []{ return std::execution::just(0); }); (void)s; printf("ok\n"); }'''),
 dict(slug="14-execution-when-all", feature="std::execution::when_all", paper="P2300R10", page="execution/when_all",
      code=r'''#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::when_all(std::execution::just(1), std::execution::just(2)); (void)s; printf("ok\n"); }'''),
 dict(slug="15-execution-into-variant", feature="std::execution::into_variant", paper="P2300R10", page="execution/into_variant",
      code=r'''#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::into_variant(std::execution::just(1, 2.5)); (void)s; printf("ok\n"); }'''),
 dict(slug="16-execution-stopped-as-optional", feature="std::execution::stopped_as_optional", paper="P2300R10", page="execution/stopped_as_optional",
      code=r'''#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::stopped_as_optional(std::execution::just(5)); (void)s; printf("ok\n"); }'''),
 dict(slug="17-execution-stopped-as-error", feature="std::execution::stopped_as_error", paper="P2300R10", page="execution/stopped_as_error",
      code=r'''#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::stopped_as_error(std::execution::just(5), 42); (void)s; printf("ok\n"); }'''),
 dict(slug="18-is-within-lifetime", feature="std::is_within_lifetime", paper="P2641R4", page="types/is_within_lifetime",
      code=r'''#include <type_traits>
#include <cstdio>
union U { int i; float f; };
constexpr U u{.i = 7};
int main(){ printf("iwl=%d\n", (int)std::is_within_lifetime(&u.i)); }'''),
 dict(slug="19-ranges-concat-view", feature="std::ranges::concat_view", paper="P2542R8", page="ranges/concat_view",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2}, b{3,4,5};
  std::ranges::concat_view v(a, b);
  int n = 0, sum = 0;
  for (int x : v) { ++n; sum += x; }
  printf("n=%d sum=%d\n", n, sum); }'''),
 dict(slug="20-ranges-cache-latest-view", feature="std::ranges::cache_latest_view (views::cache_latest)", paper="P3138R5", page="ranges/cache_latest_view",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3};
  auto v = std::views::cache_latest(a);
  int s = 0; for (int x : v) s += x;
  printf("s=%d\n", s); }''', page_missing=True,
      note="本地 cppreference 镜像无 ranges/cache_latest_view.html（页面不存在）；按 P3138R5 views::cache_latest 用例实测"),
]
