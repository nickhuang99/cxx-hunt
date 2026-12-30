// P0220R1 — std::optional (C++17)
#include <optional>
#include <cstdio>
#include <string>
#include <utility>

struct S {
    int x;
    explicit S(int v) : x(v) { std::printf("ctor %d\n", v); }
    S(const S& o) : x(o.x) { std::printf("copy %d\n", o.x); }
    S(S&& o) : x(o.x) { std::printf("move %d\n", o.x); }
    ~S() { std::printf("dtor %d\n", x); }
};

int main() {
    std::optional<std::string> o = std::string("hi");
    std::optional<std::string> e;
    std::printf("%d %d %zu\n", (int)o.has_value(), (int)e.has_value(), o->size());
    std::printf("%s %s\n", o.value_or("none").c_str(), e.value_or("none").c_str());
    o = std::nullopt;
    std::printf("%d\n", (int)o.has_value());
    // value() on empty throws bad_optional_access
    try {
        (void)e.value();
        std::printf("no-throw\n");
    } catch (const std::bad_optional_access&) {
        std::printf("bad-optional-access\n");
    }
    // emplace destroys previous value first; reset calls the destructor exactly once
    {
        std::optional<S> s;
        s.emplace(5);
        s.emplace(6);
        std::printf("%d\n", s->x);
        s.reset();
        s.reset();
    }
    // engaged zero value vs disengaged
    std::optional<int> n = 0;
    std::optional<int> d;
    std::printf("%d %d %d\n", (int)n.has_value(), *n, (int)(d.has_value()));
    std::printf("%d\n", (int)(n == std::optional<int>(0)));
    std::printf("%d\n", (int)(n > d));   // engaged > disengaged
    // copy/move of optional
    std::optional<std::string> c = o;
    std::printf("%d\n", (int)c.has_value());
    auto m = std::make_optional<std::string>("mv");
    std::optional<std::string> m2 = std::move(m);
    std::printf("%s\n", m2->c_str());
    // converting construction (U -> T) and in_place construction
    std::optional<std::string> conv = "lit";
    std::printf("%s\n", conv->c_str());
    std::optional<std::string> cv(std::in_place, "ip");
    std::printf("%s\n", cv->c_str());
    // converting optional<const char*> -> optional<string>
    std::optional<const char*> pc = "from-ptr";
    std::optional<std::string> ps = pc;
    std::printf("%s\n", ps->c_str());
    std::printf("%zu\n", e.value_or("none").size());
    return 0;
}
