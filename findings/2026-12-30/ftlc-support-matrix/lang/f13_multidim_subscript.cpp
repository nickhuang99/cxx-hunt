int main(){ int a[2][3]{}; a[1][2]=5; int (&r)[2][3] = a; return r[1][2]==5?0:1; }
