#include <map>
#include <string>
#include <string_view>
int main(){ std::map<std::string, int, std::less<>> m; m.try_emplace(std::string_view("c"), 3); }
