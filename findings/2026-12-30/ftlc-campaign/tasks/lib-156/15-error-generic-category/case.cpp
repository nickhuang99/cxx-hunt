#include <system_error>
#include <cstdio>
int main() {
    const std::error_category& g = std::generic_category();
    std::error_code ec(22, g);
    printf("name=%s same=%d msg=%d\n", g.name(), (int)(&g == &std::generic_category()), (int)(ec.message() == g.message(22)));
    return 0;
}
