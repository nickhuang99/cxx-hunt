#include <optional>
#include <cstdio>
int main() {
    std::optional<int> o;
    std::printf("has=%d val=%d\n", (int)o.has_value(), o.value_or(-1));
    o = 4;
    std::printf("has=%d val=%d\n", (int)o.has_value(), *o);
    return 0;
}
