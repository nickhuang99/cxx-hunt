// valid control: requires-clause on template lambda
int main(){ auto f = []<class T>(T x) requires true { return x; }; return f(1); }
