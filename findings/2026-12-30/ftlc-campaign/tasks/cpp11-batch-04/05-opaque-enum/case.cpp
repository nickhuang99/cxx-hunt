// 05-opaque-enum — positive penetrating case (N2764, -std=c++11 [dcl.enum])
// Exercises: forward/opaque enum declaration with and without fixed underlying type,
// C++11 rule that a scoped enum always has a fixed underlying type (default int),
// enum-base on an unscoped enum, use in a struct before definition, sizeof/underlying
// values, and an enum class's fully-qualified enumerators.
#include <cstdio>
#include <vector>

enum class Color : unsigned char;   // opaque declaration, fixed underlying type
enum Plain : short;                 // unscoped opaque declaration with fixed type
enum class Scoped;                  // fixed underlying type = int by default

enum class Color : unsigned char { Red = 1, Green = 2, Blue = 255 };
enum Plain : short { P_A = -1, P_B = 300 };
enum class Scoped { S0, S1 };

struct Palette {
    Color c;        // complete type? No: Color is fixed-underlying (opaque-enough for a member)
    Plain p;
};

// An opaque-declared enum can be used before its list of enumerators is seen.
int pick(Color c) { return (int)c; }

enum class Small : char;
enum class Small : char { A = 'a' };

int main() {
    Palette pal{Color::Green, P_B};
    std::printf("color %d plain %d %d scoped %d %d sizeof %d %d %d %d pick %d small %d\n",
                (int)pal.c, (int)P_A, (int)pal.p, (int)Scoped::S0, (int)Scoped::S1,
                (int)sizeof(Color), (int)sizeof(Plain), (int)sizeof(Scoped), (int)sizeof(Small),
                pick(Color::Blue), (int)Small::A);
    return 0;
}
