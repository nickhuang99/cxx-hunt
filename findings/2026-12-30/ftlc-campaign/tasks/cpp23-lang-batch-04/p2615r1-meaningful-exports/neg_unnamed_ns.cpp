// Negative probe: exporting an unnamed namespace remains ill-formed after P2615R1
// ([module.interface]/5: an exported declaration shall not appear within an unnamed namespace;
//  export namespace {} introduces a name with internal linkage)
export module p2615_neg;
export namespace {}            // error: does not introduce any names / internal linkage
export namespace {
  int a1;                      // error: export of name with internal linkage
}
