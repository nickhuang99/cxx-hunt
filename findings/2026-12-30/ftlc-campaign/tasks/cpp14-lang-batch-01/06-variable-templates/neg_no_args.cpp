// NEGATIVE: a variable template needs template arguments to name an object.
template <typename T> constexpr T pi = T(3);
int main() { return pi; }
