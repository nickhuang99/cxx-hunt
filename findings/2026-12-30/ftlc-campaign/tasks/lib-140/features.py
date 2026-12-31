STD = None
FEATURES = [
 dict(slug='01-filesystem-path-hash-value', std='c++17', feature='std::filesystem::hash_value', paper='P0218R1', page='filesystem/path/hash value', note='', code=r"""#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    fs::path a = "abc/def", b = "abc/def", c = "abc";
    std::printf("same=%d diff=%d\n", (int)(fs::hash_value(a) == fs::hash_value(b)), (int)(fs::hash_value(a) != fs::hash_value(c)));
    return 0;
}
"""),
 dict(slug='02-filesystem-path-operator-cmp', std='c++17', feature='std::filesystem::path comparisons', paper='P0218R1', page='filesystem/path/operator cmp', note='', code=r"""#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    fs::path a = "a/b", b = "a/b", c = "a/c";
    std::printf("eq=%d ne=%d lt=%d le=%d gt=%d\n",
        (int)(a == b), (int)(a != c), (int)(a < c), (int)(a <= b), (int)(c > a));
    return 0;
}
"""),
 dict(slug='03-filesystem-path-operator-ltltgtgt', std='c++17', feature='std::filesystem::path operator<</>> ', paper='P0218R1', page='filesystem/path/operator ltltgtgt', note='', code=r"""#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    fs::path p = "dir/file";
    std::printf("slash=%d raw=%s\n", (int)(p.begin()->string() == "dir"), p.relative_path().string().c_str());
    fs::path q;
    q /= "a"; q /= "b";
    std::printf("q=%s\n", q.string().c_str());
    std::printf("cmp=%d\n", (int)(q == fs::path("a/b")));
    (void)(p < q);
    return 0;
}
"""),
 dict(slug='04-filesystem-path-operator-slash', std='c++17', feature='std::filesystem::path::operator/=', paper='P0218R1', page='filesystem/path/operator slash', note='', code=r"""#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    fs::path p = "a";
    p /= "b";
    p = p / "c.txt";
    std::printf("%s\n", p.string().c_str());
    fs::path abs = "/root";
    std::printf("abs=%s\n", (abs / "/etc/x").string().c_str());
    return 0;
}
"""),
 dict(slug='05-filesystem-path-swap2', std='c++17', feature='std::filesystem::swap(path)', paper='P0218R1', page='filesystem/path/swap2', note='', code=r"""#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    fs::path a = "one", b = "two";
    swap(a, b);
    std::printf("a=%s b=%s\n", a.string().c_str(), b.string().c_str());
    return 0;
}
"""),
 dict(slug='06-filesystem-path-u8path', std='c++17', feature='std::filesystem::u8path', paper='P0218R1', page='filesystem/path/u8path', note='', code=r"""#include <filesystem>
#include <string>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::string s = "dir/f.txt";
    fs::path p = fs::u8path(s.begin(), s.end());
    fs::path q = fs::u8path("x/y");
    std::printf("p=%s q=%s\n", p.string().c_str(), q.string().c_str());
    return 0;
}
"""),
 dict(slug='07-filesystem-status-known', std='c++17', feature='std::filesystem::status_known', paper='P0218R1', page='filesystem/status known', note='', code=r"""#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    fs::file_status st = fs::status("/etc/hostname", ec);
    fs::file_status ns = fs::file_status(fs::file_type::not_found);
    std::printf("known=%d err_known=%d\n", (int)fs::status_known(st), (int)fs::status_known(ns));
    return 0;
}
"""),
 dict(slug='08-header', std='c++17', feature='standard headers <algorithm> <vector> <string>', paper='N3337', page='header', note='', code=r"""#include <algorithm>
#include <vector>
#include <string>
#include <cstdio>
int main() {
    std::vector<std::string> v{"b", "a"};
    std::sort(v.begin(), v.end());
    std::printf("%s%s\n", v[0].c_str(), v[1].c_str());
    return 0;
}
"""),
 dict(slug='09-header-2', std='c++17', feature='standard headers <array> <deque> <list> <forward_list> <queue> <stack>', paper='N3337', page='header', note='', code=r"""#include <array>
#include <deque>
#include <list>
#include <forward_list>
#include <queue>
#include <stack>
#include <cstdio>
int main() {
    std::array<int, 2> a{1, 2};
    std::deque<int> d{3};
    std::list<int> l{4};
    std::forward_list<int> fl{5};
    std::queue<int> q; q.push(6);
    std::stack<int> s; s.push(7);
    std::printf("%d %d %d %d %d %d\n", a[1], d[0], l.front(), fl.front(), q.front(), s.top());
    return 0;
}
"""),
 dict(slug='10-header-any', std='c++17', feature='<any> header: std::any', paper='P0220R1', page='header/any', note='', code=r"""#include <any>
#include <string>
#include <cstdio>
int main() {
    std::any a = 7;
    std::printf("int=%d has=%d\n", std::any_cast<int>(a), (int)a.has_value());
    a = std::string("s");
    std::printf("str=%s type_ok=%d\n", std::any_cast<std::string&>(a).c_str(), (int)(a.type() == typeid(std::string)));
    return 0;
}
"""),
 dict(slug='11-header-charconv', std='c++17', feature='<charconv> header: to_chars / from_chars', paper='P0067R5', page='header/charconv', note='', code=r"""#include <charconv>
#include <cstdio>
#include <cstring>
int main() {
    char buf[16];
    auto r = std::to_chars(buf, buf + 16, 1234);
    *r.ptr = 0;
    int v = 0;
    const char* s = "5678";
    auto f = std::from_chars(s, s + 4, v);
    std::printf("t=%s v=%d ec=%d\n", buf, v, (int)f.ec);
    return 0;
}
"""),
 dict(slug='12-header-cstdio', std='c++17', feature='<cstdio> header', paper='C++11', page='header/cstdio', note='', code=r"""#include <cstdio>
#include <cstring>
int main() {
    char b[32];
    std::snprintf(b, sizeof b, "%d-%s", 3, "x");
    std::printf("%s len=%d\n", b, (int)std::strlen(b));
    return 0;
}
"""),
 dict(slug='13-header-cwctype', std='c++17', feature='<cwctype> header', paper='C++11', page='header/cwctype', note='', code=r"""#include <cwctype>
#include <cstdio>
int main() {
    std::printf("alpha=%d digit=%d upper=%d\n",
        (int)(std::iswalpha(L'a') != 0), (int)(std::iswdigit(L'7') != 0), (int)(std::towupper(L'a') == L'A'));
    return 0;
}
"""),
 dict(slug='14-header-execution', std='c++17', feature='<execution> header (C++17 execution policies)', paper='P0024R2', page='header/execution', note='', code=r"""#include <execution>
#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{3, 1, 2};
    std::sort(std::execution::seq, v.begin(), v.end());
    std::printf("seq=%d%d%d\n", v[0], v[1], v[2]);
    std::printf("is_exec=%d\n", (int)std::is_execution_policy<std::execution::sequenced_policy>::value);
    return 0;
}
"""),
 dict(slug='15-header-filesystem', std='c++17', feature='<filesystem> header', paper='P0218R1', page='header/filesystem', note='', code=r"""#include <filesystem>
#include <cstdio>
int main() {
    std::filesystem::path p("a/b");
    std::printf("has_root=%d name=%s\n", (int)p.has_root_path(), p.filename().string().c_str());
    return 0;
}
"""),
 dict(slug='16-header-functional', std='c++17', feature='<functional> header', paper='C++11', page='header/functional', note='', code=r"""#include <functional>
#include <cstdio>
int main() {
    std::function<int(int)> f = [](int x){ return x + 1; };
    std::printf("f=%d less=%d\n", f(1), (int)std::less<int>()(1, 2));
    return 0;
}
"""),
 dict(slug='17-header-memory', std='c++17', feature='<memory> header', paper='C++11', page='header/memory', note='', code=r"""#include <memory>
#include <cstdio>
int main() {
    std::unique_ptr<int> p(new int(5));
    std::shared_ptr<int> s = std::make_shared<int>(6);
    std::printf("u=%d s=%d use=%d\n", *p, *s, (int)s.use_count());
    return 0;
}
"""),
 dict(slug='18-header-memory-resource', std='c++17', feature='<memory_resource> header', paper='P0220R1', page='header/memory resource', note='', code=r"""#include <memory_resource>
#include <cstdio>
int main() {
    std::pmr::monotonic_buffer_resource buf;
    std::pmr::polymorphic_allocator<int> pa(&buf);
    int* p = pa.allocate(1);
    *p = 9;
    std::printf("v=%d\n", *p);
    return 0;
}
"""),
 dict(slug='19-header-optional', std='c++17', feature='<optional> header', paper='P0220R1', page='header/optional', note='', code=r"""#include <optional>
#include <cstdio>
int main() {
    std::optional<int> o;
    std::printf("has=%d val=%d\n", (int)o.has_value(), o.value_or(-1));
    o = 4;
    std::printf("has=%d val=%d\n", (int)o.has_value(), *o);
    return 0;
}
"""),
 dict(slug='20-header-string-view', std='c++17', feature='<string_view> header', paper='P0220R1', page='header/string view', note='', code=r"""#include <string_view>
#include <cstdio>
int main() {
    std::string_view sv = "hello";
    std::printf("size=%d sub=%.3s\n", (int)sv.size(), sv.substr(0, 3).data());
    return 0;
}
"""),
]
