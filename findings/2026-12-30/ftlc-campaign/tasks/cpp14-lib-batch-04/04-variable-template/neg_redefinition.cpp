// negative probe: redefining the same variable template is ill-formed
template<class T> constexpr T x = T(0);
template<class T> constexpr T x = T(1);
int main() { return 0; }
