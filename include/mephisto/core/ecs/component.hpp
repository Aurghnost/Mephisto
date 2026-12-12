#ifndef _MEPHISTO_ECS_COMPONENT_H_INCLUDED
#define _MEPHISTO_ECS_COMPONENT_H_INCLUDED

#include <bitset>
#include <cstdint>
#include <vector>

#include "mephisto/core/ecs/component.fwd.hpp"	// ComponentTagSize
#include "mephisto/core/ecs/types.fwd.hpp"

namespace mephisto {
namespace ecs {
/**
 * Unique runtime generated tag allowing
 * to identify components
 */
class ComponentTag {
   public:
	using Value = ComponentTagSize;
	ComponentTag(TypeId tip);
	~ComponentTag() {}

	static constexpr int max_bits = 8 * sizeof(Value);
	static constexpr int max = 1 << max_bits;  //! Max number of components, should be at least 64

	//! Get the component tag actual value
	Value value() const;

	static TypeId get(ComponentTag ctag);
	static TypeId get(ComponentTag::Value ctag);
	operator Value() const;

   private:
	/**
	 * Each component type is registered in the _registered buffer
	 * and is identified by the address of his TypeInfo
	 */
	inline static std::vector<TypeId>
		_registered{};	//! List of all components's types runtime informations
	Value _value;		//! component tag actual value
};
}  // namespace ecs
}  // namespace mephisto

template <>
struct std::hash<mephisto::ecs::ComponentTag> {
	std::size_t operator()(const mephisto::ecs::ComponentTag& ctag) const noexcept {
		return ctag.value();
	}
};

#endif
