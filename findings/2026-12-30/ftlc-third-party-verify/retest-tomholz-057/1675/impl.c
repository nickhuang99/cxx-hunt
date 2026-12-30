struct node { struct node *next; };
#define info_st node
#include "info.h"
const INFO *next(const INFO *i) { return i->next; }
