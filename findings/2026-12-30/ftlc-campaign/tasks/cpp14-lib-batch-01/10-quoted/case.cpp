// N3654 — std::quoted (C++14): stream manipulator that quotes strings and escapes the delimiter.
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <cstdio>

int main() {
  // output: delimiter and escape are escaped inside the payload
  std::ostringstream os;
  std::string payload = "a\"b\\c d";
  os << std::quoted(payload);
  std::string out1 = os.str();

  // input round trip
  std::istringstream is(out1);
  std::string back;
  is >> std::quoted(back);

  // empty string round trip: outputs ""
  std::ostringstream os2;
  os2 << std::quoted(std::string());
  std::istringstream is2(os2.str());
  std::string empty_got = "x";
  is2 >> std::quoted(empty_got);

  // custom delimiter and escape characters
  std::ostringstream os3;
  os3 << std::quoted(std::string("p|q"), '|', '#');
  std::string out3 = os3.str();
  std::istringstream is3(out3);
  std::string back3;
  is3 >> std::quoted(back3, '|', '#');

  // reading an escaped delimiter/escape sequence in input
  std::istringstream is4("\"x\\\"y\\\\z\"");
  std::string back4;
  is4 >> std::quoted(back4);

  // const char* overload and mutable string overload
  std::ostringstream os5;
  os5 << std::quoted("plain");
  std::string lit = "mutable";
  std::ostringstream os6;
  os6 << std::quoted(lit);

  std::printf("out1=[%s] rt=%d empty_out=[%s] empty_ok=%d c3=[%s] c3ok=%d in4=[%s] c5=[%s] c6=[%s]\n",
              out1.c_str(), (int)(back == payload), os2.str().c_str(), (int)(empty_got.empty()),
              out3.c_str(), (int)(back3 == "p|q"), back4.c_str(), os5.str().c_str(), os6.str().c_str());
  return 0;
}
