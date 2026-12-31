// minimal repro: ADL lookup of make_error_condition(Enum) for is_error_condition_enum specialization
#include <system_error>
#include <cstdio>
enum class MyCond { fail = 1 };
namespace std { template<> struct is_error_condition_enum<MyCond> : true_type {}; }
static inline std::error_condition make_error_condition(MyCond) { return std::error_condition(1, std::generic_category()); }
int main(){ std::error_condition c = MyCond::fail; std::printf("%d\n", c.value()); return 0; }
