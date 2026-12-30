// error/error condition/is error condition enum — std::is_error_condition_enum (C++11 [syserr.errcat])
#include <system_error>
#include <cstdio>
#include <type_traits>
enum class MyCond { fail = 1 };
namespace std { template<> struct is_error_condition_enum<MyCond> : true_type {}; }
// ADL hook required by libstdc++/ISO 19.5.2: make_error_condition(MyCond) in the enum's namespace
// (the trait alone only marks the enum; the value comes from this overload).
static inline std::error_condition make_error_condition(MyCond) { return std::error_condition(1, std::generic_category()); }
int main(){
  std::error_condition c = MyCond::fail;               // enabled by the specialization
  std::error_condition d(MyCond::fail);
  std::printf("val=%d eq=%d neq=%d\n", c.value()==1, c==d, c!=std::error_condition(2, std::generic_category()));
  std::printf("trait_user=%d trait_int=%d trait_errc=%d\n",
      (int)std::is_error_condition_enum<MyCond>::value,
      (int)std::is_error_condition_enum<int>::value,
      (int)std::is_error_condition_enum<std::errc>::value);
  std::error_condition e = std::errc::invalid_argument;
  std::printf("errc_make=%d\n", e==std::make_error_condition(std::errc::invalid_argument));
  return 0;
}
