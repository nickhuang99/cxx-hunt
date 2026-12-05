// 最小化：只用特化成员定义，且成员签名用显式规范化类型
template<class T> struct A { void foo(const T); };
template<> void A<void(*)()>::foo(const void(*)()){}   // 显式类型
int main(){}
