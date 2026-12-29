template<class T> concept C = requires(T t){ t+1; };
template<C T> int f(T t){ return t+1; }
static_assert(C<int>);
int main(){ return f(1)==2?0:1; }
