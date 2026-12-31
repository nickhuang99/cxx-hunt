#include <optional>
#include <cstdio>
int main() {
    std::optional<int> o(7);
    printf("%d %d\n", *o, (int)o.has_value());
    return 0;
}
