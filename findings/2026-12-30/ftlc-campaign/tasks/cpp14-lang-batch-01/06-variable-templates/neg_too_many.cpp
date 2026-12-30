// NEGATIVE: wrong number of template arguments.
template <typename T> constexpr T pi = T(3);
int main() { return pi<int, int>; }
