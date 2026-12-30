#include <system_error>
#include <cstdio>
enum class MyE { bad = 1 };
namespace std { template <> struct is_error_code_enum<MyE> : true_type {}; }
int main() {
    std::printf("t=%d primary=%d\n", (int)std::is_error_code_enum<MyE>::value,
                (int)std::is_error_code_enum<int>::value);
    return 0;
}
