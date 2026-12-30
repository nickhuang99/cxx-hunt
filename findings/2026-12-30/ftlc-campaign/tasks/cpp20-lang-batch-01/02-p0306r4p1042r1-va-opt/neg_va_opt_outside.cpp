// __VA_OPT__ used outside a macro replacement list: ill-formed ([cpp.replace])
int main() { return 0 __VA_OPT__(+ 1); }
