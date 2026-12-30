struct S { int v; bool operator==(S) const = default; };
int main(){ S a{1}; return a == a; }
