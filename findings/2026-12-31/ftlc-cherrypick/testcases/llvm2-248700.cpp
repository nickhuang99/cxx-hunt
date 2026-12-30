template<typename T> constexpr int tensor_order = 0;      // 0 scalar, 1 vector, 2 tensor
template<typename T> constexpr int numeric_field = 0;     // 0 real, 1 complex
template<typename T> constexpr bool disable_representation = false;

// Always-true atomic constraints; they only have to be distinct expressions.
template<typename T> constexpr bool addable = true;
template<typename T> constexpr bool scalable = true;
template<typename T> constexpr bool ordered = true;
template<typename T> constexpr bool complex_api = true;
template<typename T> constexpr bool has_magnitude = true;
template<typename T> constexpr bool mag_aware = true;
template<typename T> constexpr bool fp_self = true;
template<typename T> constexpr bool fp_elem = true;
template<typename T> constexpr bool fp1 = true;
template<typename T> constexpr bool fp2 = true;
template<typename T> constexpr bool fp3 = true;
template<typename T> constexpr bool int_std = true;
template<typename T> constexpr bool int_s1 = true;
template<typename T> constexpr bool int_s2 = true;
template<typename T> constexpr bool int_u1 = true;
template<typename T> constexpr bool int_u2 = true;
template<typename T> constexpr bool int_req = true;
template<typename T, int> constexpr bool wr = true;

template<typename T> concept WeaklyRegular =
  wr<T, 0> && wr<T, 1> && wr<T, 2> && wr<T, 3> && wr<T, 4> && wr<T, 5> && wr<T, 6> && wr<T, 7> &&
  wr<T, 8> && wr<T, 9> && wr<T, 10> && wr<T, 11> && wr<T, 12> && wr<T, 13> && wr<T, 14> && wr<T, 15> &&
  wr<T, 16> && wr<T, 17> && wr<T, 18> && wr<T, 19> && wr<T, 20> && wr<T, 21> && wr<T, 22> && wr<T, 23> &&
  wr<T, 24> && wr<T, 25> && wr<T, 26> && wr<T, 27> && wr<T, 28> && wr<T, 29>;
template<typename T> concept Addable = addable<T>;
template<typename T> concept RegularAddable = Addable<T> && WeaklyRegular<T>;
template<typename T> concept ScalableWith = scalable<T>;
template<typename T> concept BaseScalar = RegularAddable<T> && ScalableWith<T>;

template<typename T> concept Real = (numeric_field<T> == 0);
template<typename T> concept Complex = (numeric_field<T> == 1);
template<typename T> concept TotallyOrdered = wr<T, 29> && ordered<T>;
template<typename T> concept RealScalar = Real<T> && BaseScalar<T> && TotallyOrdered<T>;
template<typename T> concept ComplexScalar = Complex<T> && BaseScalar<T> && complex_api<T>;
template<typename T> concept Scalar = (RealScalar<T> || ComplexScalar<T>) && tensor_order<T> == 0;

template<typename T> concept HasMagnitude = has_magnitude<T>;
template<typename T> concept Vector = Scalar<T> || (tensor_order<T> == 1 && RegularAddable<T> && HasMagnitude<T>);
template<typename T> concept Tensor = Vector<T> || (tensor_order<T> == 2 && RegularAddable<T> && HasMagnitude<T>);

template<typename T> concept UsesUnitMagnitudeAwareScaling = mag_aware<T>;
template<typename T> concept UsesFloatingPointScaling = (fp_self<T> || fp_elem<T>) && fp1<T> && fp2<T> && fp3<T>;
template<typename T> concept integral = int_std<T> || (int_s1<T> && int_s2<T>) || (int_u1<T> && int_u2<T>);
template<typename T> concept UsesIntegerScaling = integral<T> && int_req<T>;
template<typename T> concept UnitMagnitudeScalable =
  WeaklyRegular<T> && (UsesUnitMagnitudeAwareScaling<T> || UsesFloatingPointScaling<T> || UsesIntegerScaling<T>);
template<typename T> concept RepresentationBaseline = !disable_representation<T> && UnitMagnitudeScalable<T>;

template<typename T> concept ScalarRepresentation = RepresentationBaseline<T> && Scalar<T>;
template<typename T> concept VectorRepresentation = RepresentationBaseline<T> && Vector<T>;
template<typename T> concept TensorRepresentation = RepresentationBaseline<T> && Tensor<T>;

template<TensorRepresentation> consteval int grade() { return 2; }
template<VectorRepresentation> consteval int grade() { return 1; }
template<ScalarRepresentation> consteval int grade() { return 0; }

static_assert(grade<double>() == 0);  // all three overloads viable: ranked by subsumption
