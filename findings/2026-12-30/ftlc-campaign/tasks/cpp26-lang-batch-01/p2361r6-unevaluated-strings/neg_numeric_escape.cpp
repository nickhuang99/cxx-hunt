static_assert(true, "\x41");   // numeric escape sequence is ill-formed in an unevaluated string
int main() { return 0; }
