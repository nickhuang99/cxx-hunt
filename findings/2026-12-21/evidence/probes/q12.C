// constexpr coroutine-like lambda? (no) — consteval virtual in C++20
struct B { virtual consteval int f() const { return 1; } };
int main(){}
