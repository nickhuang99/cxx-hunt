template<class T> constexpr bool check(){ return sizeof(T) == 4; }
static_assert(check<int>(), "int should be 4");
int main(){}
