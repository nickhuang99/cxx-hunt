alignas(1) int g = 0; // weaker than natural alignment -> ill-formed
int main(){ return g; }
