#include <system_error>
#include <cstdio>
struct MyCond { int v; };
namespace std { template<> struct is_error_condition_enum<MyCond> : true_type {}; }
int main() {
    printf("%d %d %d\n", (int)std::is_error_condition_enum<std::errc>::value,
           (int)std::is_error_condition_enum<MyCond>::value, (int)std::is_error_condition_enum<int>::value);
    return 0;
}
