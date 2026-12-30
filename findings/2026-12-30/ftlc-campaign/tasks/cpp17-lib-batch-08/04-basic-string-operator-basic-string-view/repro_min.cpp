#include <string>
#include <string_view>
int main() {
    std::string s = "abc";
    auto p = &std::string::operator std::string_view;   // named conversion member
    return p ? 0 : 1;
}
