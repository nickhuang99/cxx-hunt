template<class T, int N> struct Span {};
template<class T, int M> struct Ref {};
template<class T, int N, class R> struct Base { Base(Span<T,N>) {} };
template<int M> struct Outer {
  template<class T, int N> struct Io : Base<T,N,Ref<T,M>> { using Base<T,N,Ref<T,M>>::Base; };
  template<class T, int N> Io(Span<T,N>) -> Io<T,N>;
};
template<class T, int N> auto make() { return Outer<0>::Io(Span<T,N>{}); }
int main() { make<int,4>(); }
