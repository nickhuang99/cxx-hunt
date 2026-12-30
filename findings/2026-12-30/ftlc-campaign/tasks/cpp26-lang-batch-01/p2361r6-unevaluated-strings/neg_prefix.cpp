static_assert(true, L"wide");   // P2361R6: unevaluated string shall have no encoding prefix
int main() { return 0; }
