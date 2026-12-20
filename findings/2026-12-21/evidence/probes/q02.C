// lambda with trailing requires clause
int main(){ auto f = []() requires true { return 1; }; return f(); }
