// minimal repro: range-type "?" without "s" is ill-formed ([format.range.formatter]/2 Table 115: ?s)
#include <format>
#include <vector>
#include <cstdio>
int main(){ std::printf("[%s]\n", std::format("{:?}", std::vector<int>{1,2}).c_str()); }
