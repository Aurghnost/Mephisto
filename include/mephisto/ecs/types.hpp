#ifndef _MEPHISTO_ECS_TYPES_H_INCLUDED
#define _MEPHISTO_ECS_TYPES_H_INCLUDED

#include <cstdint>
#include <optional>
#include "mephisto/ecs/types.fwd.hpp"
#include "mephisto/ecs/component.fwd.hpp"

namespace mephisto {
	namespace ecs {
		struct TypeInfo {
			const char * name;
			size_t size;
			uint8_t align;
			std::optional<ComponentTagSize> tag;
			
			TypeInfo(const char * name, size_t s, uint8_t align);
			/**
			* Returns the unique address of a TypeInfo object computed only once for the type T
			* All following calls to from<T> will return this same address
			*/
			template <typename T>
			static TypeId from() {
				static TypeId ti(new TypeInfo("", sizeof(T), alignof(T)));
				return ti;
			}	

			TypeInfo(const TypeInfo& ti);
			TypeInfo(const TypeInfo&& ti);

			friend std::ostream& operator<<(std::ostream &out, const TypeInfo& ti);
		};
	}
}


#endif
