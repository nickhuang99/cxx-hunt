#include <istream>
#include <sstream>
#include <iostream>
#include <cstring>

int main() {
    {
        std::istringstream in("hello world");
        char buf[6] = {};
        in >> buf;                      // reads at most 5 chars + NUL, stops at whitespace
        std::cout << "[" << buf << "] eof=" << in.eof() << " fail=" << in.fail() << " ";
        std::string rest;
        in >> rest;
        std::cout << "rest=" << rest << " ";
    }
    {
        // a token exactly filling the buffer: P0487R1 says no failbit when n-1 chars fit
        std::istringstream in("abcde");
        char buf[6] = {};
        in >> buf;
        std::cout << "[" << buf << "] fail=" << in.fail() << " ";
    }
    {
        // empty stream -> failbit
        std::istringstream in("   ");
        char buf[4] = {};
        in >> buf;
        std::cout << "emptyfail=" << in.fail() << " ";
    }
    {
        // wide-char version (CharT*)
        std::wistringstream in(L"wide token");
        wchar_t wbuf[5] = {};
        in >> wbuf;
        std::cout << "wide=" << std::is_same_v<decltype(in), std::wistringstream> << "," << (wbuf[0] == L'w') << "," << (wbuf[4] == L'\0');
    }
    std::cout << "\n";
    return 0;
}
