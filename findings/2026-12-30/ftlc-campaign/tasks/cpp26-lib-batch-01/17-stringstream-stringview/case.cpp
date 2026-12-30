#include <sstream>
#include <string_view>
#include <cstdio>
int main(){ std::stringbuf sb{std::string_view("xy")}; std::printf("%s\n", sb.str().c_str()); }
