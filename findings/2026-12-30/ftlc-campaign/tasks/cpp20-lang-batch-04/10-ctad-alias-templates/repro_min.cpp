template<class T> struct V { T a; V(T x):a(x){} };
template<class T> using AV = V<T>;
template<class T> AV(T) -> AV<T>;
int main(){ AV v{1}; return v.a - 1; }
