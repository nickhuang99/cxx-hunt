void *self = this; // could be any runtime-dependent value to force the object init to runtime
long pad[31]{1, 2, 3, 4, 5, 6, 7, 8 /* specific values dont't really matter, just here to help identify it in the asm */};
int b = 1337; // a and b are split between Base and S