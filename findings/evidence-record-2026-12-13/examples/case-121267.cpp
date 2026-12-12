struct T { template<int N> T(const char(&)[N]) {} };
struct S { S(const char(&)[5]) {} };
T t({"awoo"});
S s({"awoo"});
