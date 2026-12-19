struct S { unsigned f : 4; };
S s;
static_assert(sizeof(decltype(s.f++)) == sizeof(unsigned), "decltype control");
static_assert(sizeof(s.f++) == sizeof(unsigned), "direct sizeof");
int main() {}
