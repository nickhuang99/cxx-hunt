struct X { constexpr X(); };
struct Y { X x; int y; };
constexpr X::X() {
    ((Y*)(void*)this)->y = 10;
}

constexpr int f() {
    Y y;
    return y.y;
}
constexpr int z = f();
