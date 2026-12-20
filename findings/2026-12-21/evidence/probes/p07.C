// static_assert with lambda call in C++17 (well-formed in C++20? this is C++20 test)
static_assert([](int x){ return x; }(1) == 1);
int main(){}
