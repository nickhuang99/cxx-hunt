#include <system_error>
#include <cstring>
#include <cstdio>
struct mycat : std::error_category {
    const char* name() const { return "mycat"; }
    std::string message(int ev) const { return ev == 7 ? "seven" : "other"; }
};
int main() {
    mycat a, b;
    std::error_category& r = a;
    std::error_code ec(7, a), ed(8, b);
    printf("%d %d %d %s\n", (int)(a == a), (int)((a == b) == (a.equivalent(7, a) && b.equivalent(7, b))),
           (int)(ec == ed), r.message(7).c_str());
    return 0;
}
