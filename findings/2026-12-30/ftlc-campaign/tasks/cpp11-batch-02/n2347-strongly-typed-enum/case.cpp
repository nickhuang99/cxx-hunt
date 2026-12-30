// N2347 Strongly-typed enums — case.cpp (-std=c++11 -O0)
#include <cstdio>
#include <type_traits>

// scoped enum with fixed underlying type
enum class Color : unsigned char { Red = 1, Green, Blue = 5 };
enum struct Shape { Circle, Square, Triangle };   // default underlying: int

// forward declaration requires fixed underlying type (new in C++11)
enum class Later : short;
enum class Later : short { Alpha = -2, Beta = 300 };

// unscoped enum with fixed underlying type (also allowed by N2347)
enum Legacy : long long { LegacyA = 1LL << 40, LegacyB };

template <class E> struct Under { typedef typename std::underlying_type<E>::type type; };

int main() {
  Color c = Color::Green;
  Shape s = Shape::Square;
  Later l = Later::Beta;
  printf("c=%d s=%d l=%d size=%zu,%zu,%zu\n", (int)c, (int)s, (int)l,
         sizeof(Color), sizeof(Shape), sizeof(Later));
  printf("underlying_is_uchar=%d,%d,%d\n",
         (int)std::is_same<Under<Color>::type, unsigned char>::value,
         (int)std::is_same<Under<Shape>::type, int>::value,
         (int)std::is_same<Under<Later>::type, short>::value);
  printf("compare=%d,%d equal=%d\n", (int)(c == Color::Green), (int)(c < Color::Blue),
         (int)(Color::Green != Color::Red));
  int sw = 0;
  switch (c) { case Color::Red: sw = 1; break; case Color::Green: sw = 2; break; default: sw = 3; }
  printf("switch=%d legacy=%lld sz_legacy=%zu\n", sw, (long long)LegacyA, sizeof(Legacy));
  return 0;
}
