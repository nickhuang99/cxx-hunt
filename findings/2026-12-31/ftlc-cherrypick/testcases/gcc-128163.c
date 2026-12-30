  for (tree argtype = TYPE_ARG_TYPES (fntype); argtype;
       argtype = TREE_CHAIN (argtype))
    /* If any of the arguments have pointer or reference type, just
       add the attribute alone.  */
    if (POINTER_TYPE_P (TREE_VALUE (argtype)))
      return NULL_TREE;

