// P3034R1 (DR20): a module declaration shall not contain identifiers defined as object-like macros
#define M foo
export module M;
