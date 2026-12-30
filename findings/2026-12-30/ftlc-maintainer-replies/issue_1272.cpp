#include <cstdio>

class Cell {
    friend struct Board;
    Cell& operator=(const Cell& o) { v = o.v; return *this; }

public:
    int v = 1;
};
struct Board { Cell c; };

int main() {
    Board a, b;
    a.c.v = 5;
    b = a;
    std::printf("%d\n", b.c.v);
}
