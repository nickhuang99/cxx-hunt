#include <format>
#include <cstdio>
#include <string_view>
int main(){
  // P2757R3: basic_format_parse_context gains check_dynamic_spec<Args...>(id),
  // check_dynamic_spec_integral(id), check_dynamic_spec_string(id) ([format.parse.ctx]).
  std::basic_format_parse_context<char> ctx(std::basic_string_view<char>("{}"));
  ctx.check_dynamic_spec<int>(0);
  ctx.check_dynamic_spec_integral(0);
  ctx.check_dynamic_spec_string(0);
  std::printf("ok\n");
}
