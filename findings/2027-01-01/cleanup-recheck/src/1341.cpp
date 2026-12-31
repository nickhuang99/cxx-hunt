#include <format>
#include <string_view>
int main(){ std::basic_format_parse_context<char> ctx(std::basic_string_view<char>("{}")); ctx.check_dynamic_spec_integral(0); }
