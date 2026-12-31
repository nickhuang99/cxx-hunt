#include <system_error>
#include <cstdio>
int main() {
    const std::error_category& s = std::system_category();
    std::error_code ec(2, s);
    printf("name=%s same=%d ok=%d\n", s.name(), (int)(&s == &std::system_category()), (int)ec.message().size() > 0);
    return 0;
}
