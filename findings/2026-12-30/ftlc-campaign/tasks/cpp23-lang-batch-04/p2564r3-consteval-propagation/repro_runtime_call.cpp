// Negative probe: calling an escalated immediate function with a non-constant argument
// outside constant evaluation is ill-formed (an immediate invocation shall be a constant expression).
consteval int id(int i) { return i; }
template <class T>
constexpr int f(T t) { return t + id(t); }   // f<int> is an immediate function
int main() {
    volatile int x = 3;
    int y = f(x);                             // error: call to consteval function is not a constant expression
    return y;
}
