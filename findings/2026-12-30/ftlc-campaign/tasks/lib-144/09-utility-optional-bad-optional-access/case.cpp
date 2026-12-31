#include <optional>
#include <cstring>
#include <cstdio>
int main() {
    std::optional<int> o;
    try { (void)o.value(); }
    catch (const std::bad_optional_access& e) { std::printf("caught=%d\n", (int)(strlen(e.what()) > 0)); }
    std::printf("value_or=%d\n", o.value_or(9));
    return 0;
}
