// cpp23-lib-batch-17 / range-default-formatter<range_format::sequence> (P2286R8 [format.range.fmtdef] utility/format/ranges formatter/range default formatter sequence)
#include <format>
#include <vector>
#include <array>
#include <list>
#include <string>
#include <cstdio>
int main() {
  std::vector<int> v{1, 2, 3};
  std::array<int, 3> a{4, 5, 6};
  std::list<std::string> l{"x", "y"};
  std::vector<bool> vb{true, false};
  std::array<char, 3> cs{'a', 'b', 'c'};
  std::string s1 = std::format("{}", v);            // sequence default: [1, 2, 3]
  std::string s2 = std::format("{:n}", a);          // no brackets: 4, 5, 6
  std::string s3 = std::format("{::>3}", v);        // nested element spec
  std::string s4 = std::format("{}", l);            // strings quoted by default (escape/debug)
  std::string s5 = std::format("{::x}", v);         // nested hex: [1, 2, 3]
  std::string s6 = std::format("{:s}", cs);         // string presentation on char array: abc
  std::string s7 = std::format("{:?s}", cs);        // escaped-quoted form: "abc"
  std::printf("v=%s\nn=%s\npad=%s\nl=%s\nx=%s\ncs=%s\nq=%s\nvb=%s\n",
              s1.c_str(), s2.c_str(), s3.c_str(), s4.c_str(), s5.c_str(), s6.c_str(), s7.c_str(),
              std::format("{}", vb).c_str());
}
