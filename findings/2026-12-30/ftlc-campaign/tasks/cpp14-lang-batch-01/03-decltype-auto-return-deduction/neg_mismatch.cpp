// NEGATIVE: deduced return type must be the same for every return statement.
auto bad(bool b) { if (b) return 1; return 2.5; }
int main() { return bad(true); }
