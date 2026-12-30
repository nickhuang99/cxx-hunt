// unconstrained vs constrained in a non-subsumption context? simpler: no matching constraint
template <class T> concept C1 = (sizeof(T) > 0);
template <class T> concept C2 = (sizeof(T) > 0);
template <C1 T> void g(T) {}
template <C2 T> void g(T) {}   // ambiguous: neither subsumes the other -> ill-formed call
int main() { g(1); }
