STD = None
FEATURES = [
 dict(slug='01-atomic-atomic-is-always-lock-free', std='c++17', feature='std::atomic<T>::is_always_lock_free', paper='P0152R1', page='atomic/atomic/is always lock free', note='', code=r"""#include <atomic>
#include <cstdio>
int main() {
    std::printf("int=%d char=%d\n",
        (int)std::atomic<int>::is_always_lock_free,
        (int)std::atomic<char>::is_always_lock_free);
    std::atomic<int> x{1};
    std::printf("runtime=%d val=%d\n", (int)x.is_lock_free(), x.load());
    return 0;
}
"""),
 dict(slug='02-container-map-emplace-hint', std='c++17', feature='std::map::emplace_hint', paper='N3337', page='container/map/emplace hint', note='', code=r"""#include <map>
#include <string>
#include <cstdio>
int main() {
    std::map<int, std::string> m{{1, "a"}, {3, "c"}};
    auto it = m.emplace_hint(m.end(), 4, "d");
    auto it2 = m.emplace_hint(m.find(3), 3, "dup");
    std::printf("ins=%d,%s dup=%s size=%d\n", it->first, it->second.c_str(), it2->second.c_str(), (int)m.size());
    return 0;
}
"""),
 dict(slug='03-container-map-swap', std='c++17', feature='std::map::swap', paper='N3337', page='container/map/swap', note='', code=r"""#include <map>
#include <cstdio>
int main() {
    std::map<int, int> a{{1, 1}}, b{{2, 2}, {3, 3}};
    a.swap(b);
    std::printf("a=%d b=%d a0=%d b0=%d\n", (int)a.size(), (int)b.size(), a.begin()->first, b.begin()->first);
    return 0;
}
"""),
 dict(slug='04-container-multiset-swap', std='c++17', feature='std::multiset::swap', paper='N3337', page='container/multiset/swap', note='', code=r"""#include <set>
#include <cstdio>
int main() {
    std::multiset<int> a{1, 1, 2}, b{3};
    a.swap(b);
    std::printf("a=%d b=%d a0=%d\n", (int)a.size(), (int)b.size(), *a.begin());
    return 0;
}
"""),
 dict(slug='05-container-set-swap', std='c++17', feature='std::set::swap', paper='N3337', page='container/set/swap', note='', code=r"""#include <set>
#include <cstdio>
int main() {
    std::set<int> a{1, 2}, b{9};
    swap(a, b);
    std::printf("a=%d b=%d a0=%d b0=%d\n", (int)a.size(), (int)b.size(), *a.begin(), *b.begin());
    return 0;
}
"""),
 dict(slug='06-container-unordered-multimap-operator-cmp', std='c++17', feature='std::unordered_multimap == / !=', paper='N3337', page='container/unordered multimap/operator cmp', note='', code=r"""#include <unordered_map>
#include <string>
#include <cstdio>
int main() {
    std::unordered_multimap<int, std::string> a{{1, "x"}, {1, "y"}}, b{{1, "y"}, {1, "x"}};
    std::printf("eq=%d ne=%d\n", (int)(a == b), (int)(a != b));
    return 0;
}
"""),
 dict(slug='07-container-unordered-multimap-swap', std='c++17', feature='std::unordered_multimap::swap', paper='N3337', page='container/unordered multimap/swap', note='', code=r"""#include <unordered_map>
#include <cstdio>
int main() {
    std::unordered_multimap<int, int> a{{1, 1}, {2, 2}}, b{{3, 3}};
    a.swap(b);
    std::printf("a=%d b=%d\n", (int)a.size(), (int)b.size());
    return 0;
}
"""),
 dict(slug='08-container-unordered-multiset-swap', std='c++17', feature='std::unordered_multiset::swap', paper='N3337', page='container/unordered multiset/swap', note='', code=r"""#include <unordered_set>
#include <cstdio>
int main() {
    std::unordered_multiset<int> a{1, 1, 2}, b{5};
    a.swap(b);
    std::printf("a=%d b=%d cnt5=%d\n", (int)a.size(), (int)b.size(), (int)a.count(5));
    return 0;
}
"""),
 dict(slug='09-error-error-condition-hash', std='c++17', feature='std::hash<std::error_condition>', paper='LWG 2313 / C++11', page='error/error condition/hash', note='', code=r"""#include <system_error>
#include <functional>
#include <cstdio>
int main() {
    std::error_condition c1(1, std::generic_category()), c2(1, std::generic_category()), c3(2, std::generic_category());
    std::hash<std::error_condition> h;
    std::printf("eq_hash=%d ne_hash=%d\n", (int)(h(c1) == h(c2)), (int)(h(c1) != h(c3)));
    return 0;
}
"""),
 dict(slug='10-error-exception', std='c++17', feature='std::exception hierarchy', paper='N3337', page='error/exception', note='', code=r"""#include <exception>
#include <stdexcept>
#include <cstdio>
#include <string>
int main() {
    try { throw std::runtime_error("boom"); }
    catch (const std::exception& e) { std::printf("caught=%s\n", e.what()); }
    std::printf("what_ok=%d\n", (int)(std::string(std::exception().what()).size() > 0));
    return 0;
}
"""),
 dict(slug='11-error-uncaught-exception', std='c++17', feature='std::uncaught_exceptions / uncaught_exception', paper='N4259', page='error/uncaught exception', note='', code=r"""#include <exception>
#include <cstdio>
struct G { int before; G() : before(std::uncaught_exceptions()) {} ~G() { std::printf("in_dtor=%d\n", (int)std::uncaught_exceptions() > before); } };
int main() {
    std::printf("start=%d\n", std::uncaught_exceptions());
    try { G g; throw 1; } catch (...) {}
    std::printf("end=%d\n", std::uncaught_exceptions());
    return 0;
}
"""),
 dict(slug='12-filesystem', std='c++17', feature='std::filesystem::path basics', paper='P0218R1', page='filesystem', note='', code=r"""#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    fs::path p = "/a/b/c.txt";
    std::printf("name=%s ext=%s parent=%s\n", p.filename().string().c_str(), p.extension().string().c_str(), p.parent_path().string().c_str());
    std::printf("empty=%d\n", (int)fs::path("").empty());
    return 0;
}
"""),
 dict(slug='13-filesystem-2', std='c++17', feature='std::filesystem file status queries', paper='P0218R1', page='filesystem', note='', code=r"""#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    fs::path p = "/etc/hostname";
    bool reg = fs::is_regular_file(p, ec);
    std::printf("regular=%d exists=%d\n", (int)reg, (int)fs::exists(p, ec));
    std::printf("missing=%d\n", (int)fs::exists("/no/such/path/xyz", ec));
    return 0;
}
"""),
 dict(slug='14-filesystem-directory-iterator-begin', std='c++17', feature='std::filesystem::directory_iterator::begin', paper='P0218R1', page='filesystem/directory iterator/begin', note='', code=r"""#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    fs::directory_iterator it = fs::directory_iterator("/tmp", ec);
    std::printf("ec=%d is_end=%d\n", (int)ec.value(), (int)(it == fs::end(it)));
    return 0;
}
"""),
 dict(slug='15-filesystem-is-fifo', std='c++17', feature='std::filesystem::is_fifo', paper='P0218R1', page='filesystem/is fifo', note='', code=r"""#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    std::printf("fifo_regular=%d fifo_end=%d\n",
        (int)fs::is_fifo("/etc/hostname", ec), (int)fs::is_fifo("/tmp", ec));
    return 0;
}
"""),
 dict(slug='16-filesystem-is-other', std='c++17', feature='std::filesystem::is_other', paper='P0218R1', page='filesystem/is other', note='', code=r"""#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    std::printf("other=%d\n", (int)fs::is_other("/etc/hostname", ec));
    std::printf("missing=%d\n", (int)fs::is_other("/no/such", ec));
    return 0;
}
"""),
 dict(slug='17-filesystem-is-regular-file', std='c++17', feature='std::filesystem::is_regular_file', paper='P0218R1', page='filesystem/is regular file', note='', code=r"""#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    std::printf("reg=%d dir_reg=%d\n",
        (int)fs::is_regular_file("/etc/hostname", ec), (int)fs::is_regular_file("/tmp", ec));
    return 0;
}
"""),
 dict(slug='18-filesystem-is-socket', std='c++17', feature='std::filesystem::is_socket', paper='P0218R1', page='filesystem/is socket', note='', code=r"""#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    std::printf("sock=%d dir_sock=%d\n",
        (int)fs::is_socket("/etc/hostname", ec), (int)fs::is_socket("/tmp", ec));
    return 0;
}
"""),
 dict(slug='19-filesystem-is-symlink', std='c++17', feature='std::filesystem::is_symlink', paper='P0218R1', page='filesystem/is symlink', note='', code=r"""#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    std::printf("sym=%d regular_sym=%d\n",
        (int)fs::is_symlink("/etc/hostname", ec), (int)fs::is_symlink("/etc", ec));
    return 0;
}
"""),
 dict(slug='20-filesystem-path-hash', std='c++17', feature='std::hash<std::filesystem::path>', paper='P0218R1', page='filesystem/path/hash', note='', code=r"""#include <filesystem>
#include <functional>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::hash<fs::path> h;
    fs::path a = "/tmp/x", b = "/tmp/" "x", c = "/tmp/y";
    std::printf("same=%d diff=%d\n", (int)(h(a) == h(b)), (int)(h(a) != h(c)));
    return 0;
}
"""),
]
