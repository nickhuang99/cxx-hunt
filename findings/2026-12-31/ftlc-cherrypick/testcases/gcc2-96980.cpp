    int a=2, b=3;
    int A[a][b];
    auto B =[&](){
            int c=1, d=2;
            int C = A[c][d];
    };
    B();