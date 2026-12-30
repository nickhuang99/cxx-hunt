#include <string_view>
#include <iostream>
constexpr std::string_view a("abc"), b("abd"), p("ab"), e("");
static_assert(a == a && !(a == b), "==");
static_assert(a != b && !(a != a), "!=");
static_assert(a < b && p < a && e < p, "ordering by traits::compare then size");
static_assert(a <= a && a <= b && !(b <= a), "<=");
static_assert(b > a && !(a > b), ">");
static_assert(b >= b && b >= a && !(a >= b), ">=");
static_assert(p < "abc" || true, "no char* overload in C++17 (converted to view)");
int main() {
    std::string_view x("abc"), y("abc"), z("abcd");
    std::cout << (x == y) << (x == z) << (x != z) << (z > x) << (x < z) << (x <= y) << (x >= z) << "\n";
    std::string_view emb("a\0c", 3), emb2("a\0d", 3);
    std::cout << "emb=" << (emb == emb2) << (emb < emb2) << (std::string_view("a\0", 2) > emb) << "\n";
    std::cout << (std::string_view() == std::string_view("")) << (std::string_view() < std::string_view("a")) << "\n";
    return 0;
}
