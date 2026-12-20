// designated initializer for union member
union U { int i; float f; };
int main(){ U u{.i=1}; return u.i; }
