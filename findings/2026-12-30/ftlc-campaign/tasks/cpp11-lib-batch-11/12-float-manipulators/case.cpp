// std::fixed / std::scientific / std::hexfloat / std::defaultfloat (C++11, <ios>)
#include <iomanip>
#include <sstream>
#include <cstdio>
int main() {
    std::ostringstream a;
    a << std::fixed << std::setprecision(3) << 2.5 << ' ' << 0.125;
    std::printf("fixed=[%s]\n", a.str().c_str());
    std::ostringstream b;
    b << std::scientific << std::setprecision(2) << 1500.0;
    std::printf("scientific=[%s]\n", b.str().c_str());
    std::ostringstream c;
    c << std::hexfloat << 0.5 << ' ' << 1.5 << ' ' << 255.0;
    std::printf("hexfloat=[%s]\n", c.str().c_str());
    std::ostringstream d;
    d << std::hexfloat << 0.5 << std::defaultfloat << ' ' << 1.5 << ' ' << std::setprecision(4) << 3.0;
    std::printf("defaultfloat=[%s]\n", d.str().c_str());
    std::ostringstream e;
    e.setf(std::ios_base::fixed | std::ios_base::scientific, std::ios_base::floatfield);
    e << 2.0;
    std::printf("flags_hexfloat=[%s]\n", e.str().c_str());
    std::printf("fmtflags fixed=%ld sci=%ld floatfield_mask=%ld\n",
                (long)std::ios_base::fixed, (long)std::ios_base::scientific,
                (long)std::ios_base::floatfield);
    return 0;
}
