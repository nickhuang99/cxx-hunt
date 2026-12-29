namespace N [[deprecated]] { int f(){ return 1; } }
int main(){ return N::f()-1; }
