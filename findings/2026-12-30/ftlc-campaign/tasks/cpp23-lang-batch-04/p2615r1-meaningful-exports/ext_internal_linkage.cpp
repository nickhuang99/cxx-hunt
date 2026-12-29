// Negative probe: exporting a name with internal linkage is still ill-formed
export module p2615_neg2;
namespace { int hidden = 1; }
export int hidden;             // error: exported declaration declares a name with internal linkage
