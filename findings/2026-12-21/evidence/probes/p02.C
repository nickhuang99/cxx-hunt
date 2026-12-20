// template<class T> requires ... with nested lambda capture
template<class T> concept C = requires(T t) { [](T& x){ return x; }(t); };
struct S{}; static_assert(C<S>);
int main(){}
