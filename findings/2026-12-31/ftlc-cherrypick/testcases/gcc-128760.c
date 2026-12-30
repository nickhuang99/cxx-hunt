    int g()
    { 
            static int (*p)() = &g;  // should error
            return n;
    }