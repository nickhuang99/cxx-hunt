// P0220R1 / P0032R3 — std::any (C++17)
#include <any>
#include <cstdio>
#include <string>
#include <typeinfo>

int main() {
    std::any a = 42;
    std::printf("%d %d\n", std::any_cast<int>(a), (int)a.has_value());
    std::printf("%d\n", (int)(a.type() == typeid(int)));   // typeid comparison is portable
    a = std::string("abc");
    std::printf("%d %zu\n", (int)(a.type() == typeid(std::string)),
                std::any_cast<std::string>(a).size());
    // wrong-typed any_cast by value throws std::bad_any_cast
    try {
        (void)std::any_cast<int>(a);
        std::printf("no-throw\n");
    } catch (const std::bad_any_cast&) {
        std::printf("bad-any-cast\n");
    }
    // pointer form of any_cast returns nullptr instead of throwing
    std::string* p = std::any_cast<std::string>(&a);
    std::printf("%d %d\n", (int)(p != nullptr), (int)(std::any_cast<int>(&a) == nullptr));
    if (p) std::printf("%s\n", p->c_str());
    // empty any
    std::any e;
    std::printf("%d %d\n", (int)e.has_value(), (int)(e.type() == typeid(void)));
    bool threw = false;
    try { (void)std::any_cast<int>(e); } catch (const std::bad_any_cast&) { threw = true; }
    std::printf("%d\n", (int)threw);
    // copy keeps type+value; reset clears
    std::any b = a;
    a.reset();
    std::printf("%d %d %s\n", (int)a.has_value(), (int)b.has_value(),
                std::any_cast<std::string>(b).c_str());
    // in_place construction and swap
    std::any c(std::in_place_type<double>, 7.5);
    std::printf("%.1f\n", std::any_cast<double>(c));
    c.swap(b);
    std::printf("%d %d\n", (int)(c.type() == typeid(std::string)),
                (int)(b.type() == typeid(double)));
    // move leaves source empty-ish (valid but unspecified; observable: value moved out)
    std::any m = std::string("moved-string");
    std::any n = std::move(m);
    std::printf("%d %s\n", (int)n.has_value(), std::any_cast<std::string>(n).c_str());
    // emplace
    std::any em;
    em.emplace<int>(5);
    std::printf("%d\n", std::any_cast<int>(em));
    return 0;
}
