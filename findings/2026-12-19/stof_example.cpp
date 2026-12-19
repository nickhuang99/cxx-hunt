// cppreference / w/cpp/string/basic_string/stof — Example (draft, cxx-hunt agent)
// Design purpose: convert string to floating point; reports position of first unparsed char.
#include <iostream>
#include <string>
#include <string_view>

int main()
{
    std::string s = "3.14159abc";
    std::size_t pos = 0;
    double d = std::stod(s, &pos);
    std::cout << d << " parsed " << pos << " chars\n";      // 3.14159 parsed 7 chars

    float f = std::stof("  2.5e1");
    std::cout << f << '\n';                                 // 25

    try
    {
        (void)std::stof("not a number");                    // throws invalid_argument
    }
    catch (const std::invalid_argument& e)
    {
        std::cout << "invalid_argument thrown\n";
    }
}
