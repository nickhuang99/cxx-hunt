#include <bitset>
#include <string_view>
int main(){ std::bitset<8> b{std::string_view("10101010")}; return (int)b.count() - 4; }
