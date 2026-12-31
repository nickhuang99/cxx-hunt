A a;
F(a.x);   // Calls F(long)
F(+a.x);  // Calls F(int)
F(a.y);   // Calls F(long)
F(+a.y);  // error: use of deleted function 'void F(T) [with T = long int:33]'