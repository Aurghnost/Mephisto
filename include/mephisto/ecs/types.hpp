#ifndef _MEPHISTO_ECS_TYPES_H_INCLUDED
#define _MEPHISTO_ECS_TYPES_H_INCLUDED

#include <cstdint>
#include <optional>
#include "mephisto/ecs/types.fwd.hpp"
#include "mephisto/ecs/component.fwd.hpp"

namespace mephisto {
	namespace ecs {
		/**
		 * Stores runtime information about components types,
		 * with a unique tag generated for each type, allowing to identify it 
		 * across the whole program execution
		 */
		struct TypeInfo {
			const char * name; //! type name
			size_t size; //! type size
			uint8_t align; //! type alignment requirement
			std::optional<ComponentTagSize> tag; //! Tag if generated with TypeInfo::from<T>()
			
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
