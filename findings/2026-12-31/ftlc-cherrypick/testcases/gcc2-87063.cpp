
7) A defaulted copy/move assignment operator for class X is defined as deleted if X has:
(7.1) a variant member with a non-trivial corresponding assignment operator and X is a union-like class, or
(7.2) a non-static data member of const non-class type (or array thereof), or
(7.3) a non-static data member of reference type, or
(7.4) a direct non-static data member of class type M (or array thereof) or a direct base class M that cannot be copied/moved because overload resolution, as applied to find M's corresponding assignment operator, results in an ambiguity or a function that is deleted or inaccessible from the defaulted assignment operator.
