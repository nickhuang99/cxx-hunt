#include <string_view>
#include <cstdio>
int main() {
    std::string_view sv = "hello";
    std::printf("size=%d sub=%.3s\n", (int)sv.size(), sv.substr(0, 3).data());
    return 0;
}
