void g() noexcept;
int h(void (&)() noexcept); // #1
int h(void (&)());          // #2
int j = h(g);               // calls #1, an exact match, rather than #2, a function pointer conversion
