// friend Ts... must NOT make unrelated F a friend
struct A {};
template<class... Ts> struct Y { friend Ts...; private: int x = 7; };
struct F { int get(Y<A>& y) const { return y.x; } };
int main() { Y<A> y; F f; return f.get(y); }
