int main(){ auto f = []() requires true { return 1; }; return f(); }
