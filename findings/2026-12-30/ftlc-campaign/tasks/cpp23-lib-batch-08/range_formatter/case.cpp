#include <format>
#include <array>
#include <vector>
#include <string>
#include <cstdio>
struct Wrap { std::array<int,2> v{{9,10}}; };
template<> struct std::formatter<Wrap> {
  std::range_formatter<int> rf;
  constexpr auto parse(std::format_parse_context& pc) { return rf.parse(pc); }
  auto format(const Wrap& w, std::format_context& fc) const { return rf.format(w.v, fc); }
};
int main(){
  std::array<int,3> a{1,2,3};
  std::array<std::string,2> sa{"a","b"};
  std::printf("A=%s\n", std::format("{}", a).c_str());
  std::printf("B=%s\n", std::format("{::d}", a).c_str());
  std::printf("C=%s\n", std::format("{:n}", a).c_str());
  std::printf("D=%s\n", std::format("{::02x}", a).c_str());
  std::printf("H=%s\n", std::format("{}", Wrap{}).c_str());
  std::printf("I=%s\n", std::format("{:n}", Wrap{}).c_str());
  std::printf("J=%s\n", std::format("{:n:_^4}", a).c_str());
  std::printf("K=%s\n", std::format("{}", sa).c_str());
  std::printf("N=%s\n", std::format("{:?s}", std::array<char,2>{'x','y'}).c_str());
  std::range_formatter<int> rf;
  rf.set_brackets("{", "}");
  rf.set_separator("|");
  static_assert(std::is_same_v<decltype(rf.underlying()), std::formatter<int,char>&>);
  std::printf("Q=%d\n", (int)(std::is_same_v<decltype(rf.underlying()), std::formatter<int,char>&>));
}
