struct Vector3;
template <class T, unsigned = sizeof(T*)> class Vector {
  using I = T;
  Vector<I>* t;
};


template <typename Td, typename Ts>
void FitBuffer(Vector<Td>, Ts);
template <typename T>
void FitBuffer(Vector<Vector3>, T);
void SetVertexBufferData() {
  Vector<Vector3> bufferData;
  FitBuffer(bufferData, 0);
}
