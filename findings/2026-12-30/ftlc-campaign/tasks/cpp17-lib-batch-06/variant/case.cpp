// std::variant (P0088R3) — C++17: 替代类型访问、访问器、异常、比较、monostate。
#include <variant>
#include <string>
#include <cstdio>
#include <vector>

struct Visitor {
    void operator()(int i) const { std::printf("int:%d\n", i); }
    void operator()(const std::string& s) const { std::printf("str:%s\n", s.c_str()); }
    void operator()(double d) const { std::printf("dbl:%.2f\n", d); }
};

using V = std::variant<int, std::string, double>;

int main() {
    V v(42);
    std::printf("index=%zu holds_int=%d\n", v.index(), (int)std::holds_alternative<int>(v));
    std::printf("get=%d\n", std::get<int>(v));
    v = std::string("hi");
    std::printf("index=%zu holds_str=%d size=%zu\n", v.index(),
                (int)std::holds_alternative<std::string>(v),
                std::get<std::string>(v).size());
    // 类型不匹配 get -> bad_variant_access
    try {
        (void)std::get<int>(v);
        std::printf("no-throw\n");
    } catch (const std::bad_variant_access&) {
        std::printf("bad_variant_access\n");
    }
    // get_if 指针形式
    std::printf("get_if_int=%d get_if_str=%d\n",
                (int)(std::get_if<int>(&v) == nullptr),
                (int)(std::get_if<std::string>(&v) != nullptr));
    // visit 多替代 + 返回
    std::visit(Visitor{}, v);
    v = 3.5;
    std::visit(Visitor{}, v);
    // 返回值/逗号折叠
    auto r = std::visit([](auto&& x) -> int { return (int)sizeof(x); }, v);
    std::printf("visit_ret=%d\n", r);
    // 比较: index 优先
    V x = std::string("a"), y = std::string("b");
    std::printf("x<y=%d idx_x=%zu\n", (int)(x < y), x.index());
    V n(0);
    std::printf("n<idx0? n.idx=%zu n<strvar=%d\n", n.index(), (int)(n < y));
    // monostate
    std::variant<std::monostate, int> ms;
    std::printf("mono_idx=%zu\n", ms.index());
    // in_place_index
    std::variant<std::monostate, std::string, int> ip(std::in_place_index<1>, "inplace");
    std::printf("ip_idx=%zu ip=%s\n", ip.index(), std::get<1>(ip).c_str());
    // 多访问器
    V v1(1), v2(2.0);
    int idx = std::visit([](auto&& a, auto&& b) {
        return (int)std::is_same<decltype(a), decltype(b)>::value;
    }, v1, v2);
    std::printf("same_type=%d\n", idx);
    return 0;
}
