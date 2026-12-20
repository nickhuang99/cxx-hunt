// invalid: non-local explicit capture without -pedantic
int g;
int main(){ auto f = [g]{ return g; }; return f(); }
