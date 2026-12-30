#include <expected>
#include <string>
#include <cstdio>
using E = std::expected<int, std::string>;
E parse(bool ok){ if(ok) return 42; return std::unexpected(std::string("bad")); }
int main(){
    auto a = parse(true);
    auto b = parse(false);
    auto c = a.and_then([](int v){ return E(v + 1); });
    auto d = b.transform_error([](const std::string& s){ return (int)s.size(); });
    std::expected<void,int> ev;
    static_assert(std::is_same_v<decltype(a.value()), int&>);
    std::printf("%d %d %d %d %d\n", *a, *c, (int)b.has_value(), d.error(), (int)ev.has_value());
    try { (void)b.value(); } catch (const std::bad_expected_access<std::string>& e) { std::printf("threw:%s\n", e.error().c_str()); }
}
