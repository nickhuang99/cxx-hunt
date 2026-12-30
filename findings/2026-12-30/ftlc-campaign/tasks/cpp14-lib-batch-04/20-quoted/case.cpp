// 20 std::quoted (N3654 C++14) — stream manipulator that quotes strings and escapes delimiter
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <cstdio>

int main() {
    std::string payload = "a\"b\\c d";
    std::ostringstream os;
    os << std::quoted(payload);
    std::string out1 = os.str();

    std::istringstream is(out1);
    std::string back;
    is >> std::quoted(back);

    std::ostringstream os2;
    os2 << std::quoted(std::string());
    std::istringstream is2(os2.str());
    std::string empty_got = "x";
    is2 >> std::quoted(empty_got);

    std::ostringstream os3;
    os3 << std::quoted(std::string("p|q"), '|', '#');
    std::string out3 = os3.str();
    std::istringstream is3(out3);
    std::string back3;
    is3 >> std::quoted(back3, '|', '#');

    // input with escaped delimiter/escape
    std::istringstream is4("[\"x\\\"y\\\\z\"]");
    // no: parse a quoted token without []: use delimiter '"'
    std::istringstream is5("\"x\\\"y\\\\z\"");
    std::string back5;
    is5 >> std::quoted(back5);

    // const char* overload inserts same quoting; mutable std::string overload extracts
    std::ostringstream os6;
    os6 << std::quoted("plain");
    std::string mutable_s;
    std::istringstream is6(os6.str());
    is6 >> std::quoted(mutable_s);

    std::printf("out1=[%s] rt=%d back=%s empty_out=[%s] empty_ok=%d c3=[%s] c3ok=%d in5=[%s] c5=[%s] c6=[%s]\n",
                out1.c_str(), int(back == payload), back.c_str(), os2.str().c_str(),
                int(empty_got.empty()), out3.c_str(), int(back3 == "p|q"), back5.c_str(),
                os6.str().c_str(), mutable_s.c_str());
    (void)is4;
    return 0;
}
