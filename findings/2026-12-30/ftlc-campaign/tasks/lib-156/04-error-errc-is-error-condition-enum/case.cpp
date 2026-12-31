#include <system_error>
#include <type_traits>
#include <cstdio>
int main() {
    printf("%d %d\n", (int)std::is_error_condition_enum<std::errc>::value,
           (int)std::is_error_condition_enum<int>::value);
    return 0;
}
