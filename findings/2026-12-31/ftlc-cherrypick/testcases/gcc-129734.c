struct { S d[1]; } f = { 0 };
T *g = f.d;
g[e] = 1;
a = f.d[0];
typeof(f.d[0]) *p = f.d;
if (a != 1)
      __builtin_abort();