template<int N> using LN = decltype([](int x){ return x + N; });
template<class T> struct Nm { static constexpr const char* get(){ return __PRETTY_FUNCTION__; } };
extern "C" int puts(const char*);
int main(){ puts(Nm<LN<1>>::get()); puts(Nm<LN<1>>::get()); }
