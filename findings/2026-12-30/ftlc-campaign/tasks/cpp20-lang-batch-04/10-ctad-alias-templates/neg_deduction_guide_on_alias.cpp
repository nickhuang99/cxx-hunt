// Negative: a deduction guide may NOT be declared for an alias template [temp.deduct.guide]/1
template<class T> struct V { T a; V(T x):a(x){} };
template<class T> using AV = V<T>;
template<class T> AV(T) -> AV<T>;     // ill-formed: alias template cannot have a deduction guide
int main(){ AV v{1}; return v.a - 1; }
