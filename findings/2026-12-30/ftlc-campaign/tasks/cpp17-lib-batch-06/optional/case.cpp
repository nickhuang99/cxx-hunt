// std::optional (P0220R1) — C++17: 值语义、空状态、异常、比较、单子操作。
#include <optional>
#include <string>
#include <cstdio>
#include <utility>

struct Track {
    int id;
    Track(int i) : id(i) { std::printf("ctor %d\n", id); }
    Track(const Track& o) : id(o.id) { std::printf("copy %d\n", id); }
    Track(Track&& o) noexcept : id(o.id) { std::printf("move %d\n", id); }
    ~Track() { std::printf("dtor %d\n", id); }
};

std::optional<int> parse(const char* s) {
    if (*s == 'x') return std::nullopt;
    return std::atoi(s);
}

int main() {
    std::optional<std::string> o;                 // 默认空
    std::printf("empty=%d\n", (int)o.has_value());
    o = std::string("hello");                     // 赋值激活
    std::printf("val=%s size=%zu\n", o->c_str(), o->size());
    std::optional<int> a = 0, b;                  // 有值 0 vs 空
    std::printf("a.has=%d b.has=%d a<b=%d a==0=%d\n",
                (int)a.has_value(), (int)b.has_value(),
                (int)(a < b), (int)(a == std::optional<int>(0)));
    try {
        (void)b.value();                          // 空 value() 抛 bad_optional_access
        std::printf("no-throw\n");
    } catch (const std::bad_optional_access&) {
        std::printf("bad_optional_access\n");
    }
    std::printf("value_or=%d\n", b.value_or(42));
    // emplace 先析构旧值再构造
    {
        std::optional<Track> t;
        t.emplace(1);
        t.emplace(2);
        std::printf("t.id=%d\n", t->id);
        t.reset();
        t.reset();                                // 空 reset 无副作用
    }
    // 移动后源 optional 仍 engaged (标准: 移动后源的值状态由 T 决定; 此处 T=int)
    std::optional<std::string> c = o;
    std::optional<std::string> m = std::move(c);
    std::printf("m=%s\n", m->c_str());
    // and_then / transform 是 C++23，这里用 C++17 可用的 or_else 替代为普通判断。
    auto try_op = std::optional<long>(3) ;
    std::printf("long=%ld\n", try_op.value());
    // 转换构造 + in_place + make_optional
    std::optional<std::string> ip(std::in_place, 3, 'z');
    std::printf("ip=%s\n", ip->c_str());
    auto mo = std::make_optional<std::string>("mk");
    std::printf("mo=%s\n", mo->c_str());
    // 比较: 空 < 有值, 任意两个空相等
    std::optional<int> e1, e2;
    std::printf("e==e=%d e<e=%d\n", (int)(e1 == e2), (int)(e1 < e2));
    return 0;
}
