class B {};
struct Y { friend class A, B; private: int x = 7; };
class A { public: int peek(Y& y) const { return y.x; } };
int main() { Y y; A a; return a.peek(y) - 7; }
