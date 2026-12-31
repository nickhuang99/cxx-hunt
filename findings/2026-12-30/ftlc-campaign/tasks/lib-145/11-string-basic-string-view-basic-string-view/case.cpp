#include <string_view>
#include <cstdio>
int main() {
    std::string_view sv("hello");
    std::printf("%d\n", (int)sv.size());
    return 0;
}
