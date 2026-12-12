#ifndef _MEPHISTO_ECS_TYPES_H_INCLUDED
#define _MEPHISTO_ECS_TYPES_H_INCLUDED

#include <cstdint>
#include <optional>

#include "mephisto/core/ecs/component.fwd.hpp"
#include "mephisto/core/ecs/types.fwd.hpp"

namespace mephisto {
namespace ecs {
/**
 * Stores runtime information about components types,
 * with a unique tag generated for each type, allowing to identify it
 * across the whole program execution
 */
struct TypeInfo {
	using Destructor = void (*)(void*);

	const char* name;					  //! type name
	size_t size;						  //! type size
	uint8_t align;						  //! type alignment requirement
	Destructor destructor;				  //! type destructor, nullptr if none
	std::optional<ComponentTagSize> tag;  //! Tag if generated with TypeInfo::from<T>()

	TypeInfo(const char* name, size_t s, uint8_t align, Destructor destructor);

	/**
	 * Returns the unique address of a TypeInfo object computed only once for the type T
	 * All following calls to from<T> will return this same address
	 */
	template <typename T>
	static TypeId from() {
		static TypeId ti(
			new TypeInfo(typeid(T).name(), sizeof(T), alignof(T), get_destructor<T>()));
		return ti;
	}
	TypeInfo(const TypeInfo& ti);
	TypeInfo(const TypeInfo&& ti);

	friend std::ostream& operator<<(std::ostream& out, const TypeInfo& ti);

   private:
	template <typename T>
	static void destroy(void* ptr) {
		static_cast<T*>(ptr)->~T();
	}

	template <typename T>
	static constexpr Destructor get_destructor() {
		if constexpr (std::is_trivially_destructible_v<T>)
			return nullptr;
		else
			return &destroy<T>;
	}
};
}  // namespace ecs
}  // namespace mephisto

#endif
