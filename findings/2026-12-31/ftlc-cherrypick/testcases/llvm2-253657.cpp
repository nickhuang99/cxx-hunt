enum E { Neg = -1 };            // underlying type is int
enum F : long { Zero };         // C23 fixed underlying type

extern const enum E a;
extern const int a;             // error: redeclaration with a different type

extern volatile int b;
extern volatile enum E b;       // error: redeclaration with a different type

void f(const enum E *);
void f(const int *);            // error: conflicting types for 'f'

extern const enum F c;
extern const long c;            // error: redeclaration with a different type

_Static_assert(_Generic((const enum E *)0, const int * : 1, default : 0), "");  // fails
_Static_assert(_Generic((volatile long *)0, volatile enum F * : 1, default : 0), ""); // fails

// The unqualified and _Atomic cases already work:
extern enum E d;
extern int d;                   // OK
_Static_assert(_Generic((enum E *)0, int * : 1, default : 0), "");  // OK
