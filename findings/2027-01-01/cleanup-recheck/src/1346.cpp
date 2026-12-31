#include <sstream>
#include <string_view>
int main(){ std::stringbuf sb{std::string_view("xy")}; return (int)sb.str().size() - 2; }
