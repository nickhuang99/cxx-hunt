// 默认模板实参本身是 lambda, 且被延迟实例化使用
template<class T = decltype([]{})> constexpr int sz(){ return sizeof(T); }
static_assert(sz<>() == 1);
int main(){}
