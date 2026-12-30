// explicit template argument list on a lambda without template-parameter-list -> ill-formed
int main() { auto l = [](int x){ return x; }; return l.operator()<int>(1); }
