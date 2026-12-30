  if (cxx_dialect >= cxx11)
pedwarn (loc, OPT_Wwrite_strings,
	 "ISO C++ forbids converting a string constant to %qT",
	 totype);
  else
warning_at (loc, OPT_Wwrite_strings,
	    "deprecated conversion from string constant to %qT",
	    totype);