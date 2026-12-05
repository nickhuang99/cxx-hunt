template<class T> struct P { static constexpr int v=0; };
template<class T> struct P<P<T>> { static constexpr int v=1; };
template<class T> struct Q { };
template<> struct Q<decltype(+[]{})> { static constexpr int v=1; };
int main(){}
