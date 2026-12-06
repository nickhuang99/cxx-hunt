// h3mtxt ObjectPropertiesVariant.h 结构复现（自足版：真实头文件的类骨架 + 桩类型）
// 关键结构：类作用域内的 consteval 静态成员模板，被同一类的别名模板 AlternativeImpl
// 在定义之前调用；Traits 的部分特化把它展开成 std::variant；类内 static_assert 再次调用。
#include <cstddef>
#include <type_traits>
#include <variant>

namespace h3m
{
  enum class ObjectPropertiesType { NONE, A, B };
  inline constexpr std::size_t kNumObjectPropertiesTypes = 3;

  template<ObjectPropertiesType T> struct ObjectProperties { void* raw; };

  namespace Detail_NS
  {
    template<class T> class NonInlineAlternative { T* impl_ = nullptr; };
  }

  class ObjectPropertiesVariant
  {
    // The size of the inline storage (in bytes).
    static constexpr std::size_t kInlineStorageSize = sizeof(void*);

    template<ObjectPropertiesType T>
    static consteval bool isInline()
    {
      return (sizeof(ObjectProperties<T>) <= kInlineStorageSize) &&
             (alignof(ObjectProperties<T>) <= alignof(void*));
    }

    template<ObjectPropertiesType T>
    using AlternativeImpl = std::conditional_t<isInline<T>(), ObjectProperties<T>,
                                              Detail_NS::NonInlineAlternative<ObjectProperties<T>>>;

    template<class T> struct Traits;

    template<std::size_t... object_property_type_indices>
    struct Traits<std::index_sequence<object_property_type_indices...>>
    {
      using type = std::variant<AlternativeImpl<static_cast<ObjectPropertiesType>(object_property_type_indices)>...>;
    };

  public:
    using Impl = typename Traits<std::make_index_sequence<kNumObjectPropertiesTypes>>::type;

    static_assert(isInline<ObjectPropertiesType::NONE>(),
                  "ObjectProperties<ObjectPropertiesType::NONE> must be stored in the inline storage.");

    Impl impl_;
  };
}

int main() { return 0; }
