// alias template to lambda closure type (CWG 2794 family)
using L = decltype([](int x){ return x; });
static_assert(sizeof(L) > 0);
int main(){}
