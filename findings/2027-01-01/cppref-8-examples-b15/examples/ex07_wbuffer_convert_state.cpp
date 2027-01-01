#include <codecvt>
#include <cwchar>
#include <iostream>
#include <locale>
#include <sstream>

int main()
{
    std::wbuffer_convert<std::codecvt_utf8<wchar_t>> conv(std::cout.rdbuf());
    conv.rdbuf()->sputn("abc\n", 4);
    conv.rdbuf()->pubsync();

    // state() returns the current conversion state (std::mbstate_t)
    auto st = conv.state();
    std::cout << std::boolalpha << "state initial: " << (std::mbsinit(&st) != 0) << '\n';
}
