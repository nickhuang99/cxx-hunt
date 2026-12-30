// constraint not satisfied -> ill-formed ([temp.constr])
template <class T> requires (sizeof(T) == 0) void f(T) {}
int main() { f(1); }
