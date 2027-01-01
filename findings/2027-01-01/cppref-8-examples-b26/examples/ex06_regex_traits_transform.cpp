#include <iostream>
#include <regex>
#include <string>

int main()
{
    std::regex_traits<char> traits;
    const std::string s = "aAnti";

    // transform() maps the range into its primary collation key string
    std::string key = traits.transform(s.begin(), s.end());
    std::cout << "key length = " << key.size() << '\n'
              << std::boolalpha << "key[0]==key[1]: " << (key[0] == key[1]) << '\n';
}
