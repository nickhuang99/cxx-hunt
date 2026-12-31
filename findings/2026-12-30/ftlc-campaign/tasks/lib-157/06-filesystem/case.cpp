#include <filesystem>
#include <cstdio>
int main() {
    std::filesystem::path p("/tmp/x");
    printf("%d\n", (int)p.string().size());
    return 0;
}
