#include <system_error>
#include <cstdio>
struct MyErr { int v; };
namespace std { template<> struct is_error_code_enum<MyErr> : true_type {}; }
int main() {
    printf("%d %d %d\n", (int)std::is_error_code_enum<std::errc>::value,
           (int)std::is_error_code_enum<MyErr>::value, (int)std::is_error_code_enum<int>::value);
    return 0;
}
