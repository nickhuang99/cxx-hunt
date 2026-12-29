// Negative probe: taking the address of an escalated immediate function is ill-formed
// ([expr.const]: taking address of an immediate function)
consteval int id(int i) { return i; }
template <class T>
constexpr int f(T t) { return t + id(t); }   // f<int> is an immediate function
auto p = &f<int>;                             // error: taking address of an immediate function
int main() { return 0; }
