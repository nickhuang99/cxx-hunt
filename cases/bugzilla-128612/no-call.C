using ty = decltype([] { return 0; });
static_assert(__is_same(ty, ty));
int main() {}
