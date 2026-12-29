// mutable/constexpr without () requires C++23; in C++20 ill-formed
int main(){ auto f = [] mutable { return 1; }; auto g = [] noexcept { return 2; }; return f()+g()-3; }
