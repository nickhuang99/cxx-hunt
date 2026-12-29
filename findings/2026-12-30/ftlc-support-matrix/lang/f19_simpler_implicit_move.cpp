struct S { S()=default; S(const S&)=delete; S(S&&)=default; };
S f(S&& s){ return s; }
int main(){ S s; S t = f(static_cast<S&&>(s)); (void)t; return 0; }
