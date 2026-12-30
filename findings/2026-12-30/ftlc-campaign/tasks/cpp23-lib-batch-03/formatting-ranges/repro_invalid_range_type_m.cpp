// minimal repro: range-type "m" requires T = pair or tuple<2> ([format.range.formatter] Table 115)
#include <format>
#include <vector>
#include <cstdio>
int main(){ std::printf("[%s]\n", std::format("{:m}", std::vector<int>{1,2}).c_str()); }
