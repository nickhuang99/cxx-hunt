// simpler P0641R2 probe: a defaulted move ctor must be defined as deleted when a member's move ctor is deleted
struct M { M() = default; M(M&&) = delete; M(const M&) = default; };
struct W { M m; W() = default; W(W&&) = default; };
int main() { W w; W w2(static_cast<W&&>(w)); return w2.m == w.m ? 0 : 0; }
