// 判别：在"模板特化声明"语境里，decltype(+lambda) 是否仍与 void(*)() 同型
template<class T> struct A { int who(){ return 0; } };
template<> struct A<void(*)()> { int who(){ return 1; } };
template<class T,class U> struct Same { static constexpr bool v=false; };
template<class T> struct Same<T,T> { static constexpr bool v=true; };

// 在模板上下文（复制出错语境）求值
template<class Dummy> struct Check {
  static constexpr bool same = Same<decltype(+[]{}), void(*)()>::v;
  static constexpr int  hit  = A<decltype(+[]{})>{}.who();
};
static_assert(Check<int>::same, "模板语境下应同型");
static_assert(Check<int>::hit == 1, "模板语境下应命中特化");
int main(){}
