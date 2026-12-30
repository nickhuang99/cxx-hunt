#include "project_internal_config.h"   // <- fails to resolve: fatal error, but -ferror-limit=0 keeps going

typedef unsigned int uidx;
typedef struct Expr Expr;
struct Operator;

struct SomeHandle {
  /** implementation-specific state */
  void *state;

  /** number of unique keys stored (not counting reserved 0)
   *  @note some clarifying note here.
   */
  uidx num_keys;

  /** the actual values
   *  @note some other clarifying note here.
   */
  Expr **values;

  /** installs a key into the table */
  int (*put_keys)(struct SomeHandle *, uidx *, uidx *, Expr **, uidx *, uidx *, UnresolvedParamType *);
};
