#include <cstdio>

namespace geo { double area(double w, double h) { return w * h; } }
int area(int w, int h) { return w * h; }

using namespace geo;

double width() { return 2.5; }

int main() {
    double w = width();
    printf("%g\n", double(area(w, 2.0)));
    printf("%g\n", double(area(width(), 2.0)));
}
