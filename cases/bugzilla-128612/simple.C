using ty = decltype([] { return 0; }());
int main() { return ty{}; }
