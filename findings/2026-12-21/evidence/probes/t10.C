int main(){ int a=1,b=2; auto f = [a=a, b=b]{ return a+b; }; return f(); }
