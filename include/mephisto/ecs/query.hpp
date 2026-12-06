#ifndef _MEPHISTO_ECS_QUERY_H_INCLUDED
#define _MEPHISTO_ECS_QUERY_H_INCLUDED

#include "mephisto/ecs/archetype.hpp"

namespace mephisto {
	namespace ecs {
	template <typename T>
		class Query {
		public:
			Query() = default;
			Query(std::vector<Archetype*> archs) : 
				_archs(archs)
			{}
			~Query() = default;

			class Iterator {
				using iterator_category = std::forward_iterator_tag;
				using difference_type = std::ptrdiff_t;
				using value_type = T;
				using pointer = value_type*;
				using reference = value_type&;
			public:
				Iterator(const Iterator& it) = default;
				Iterator() = default;
				Iterator(const std::vector<Archetype*>& archs, std::size_t indice) :
					_archs(archs),
					_indice(indice)
				{
					if (indice < archs.size()) {
						_table_it = archs[indice]->begin<T>();
						_current = *_table_it;
					}
				}

				value_type operator*() const {
					return _current;
				}

				pointer operator->() {
					return &_current;
				}

				// Issue : 
				// the iterator must not iterates twice on the same archetype and thus must memoize in some memory efficient way 
				// the already seen archetypes
				// Issue is the archetypes are identified by a components set. One wants a more O(1) solution
				// Naive: just use basic graph parsing algorithm with a visited hashtable
				Iterator& operator++() {
					_table_it++;
					while (_table_it == _archs[_indice]->end<T>()) {
						_indice++;
						if (_indice == _archs.size()) {
							return *this;
						}
						_table_it = _archs[_indice]->begin<T>();
					}
					_current = *_table_it;
					return *this;
				}
				
				Iterator operator++(int) {
					Iterator retvalue = *this;
					++(*this);
					return retvalue;
				}

				bool operator==(Iterator other) const {
					return _indice == other._indice 
						&& _archs == other._archs 
						&& (_indice == _archs.size() || _table_it == other._table_it);
				}
				bool operator!=(Iterator other) const {return !(*this == other);}

			private:
				const std::vector<Archetype*>& _archs;
				std::size_t _indice;
				Archetype::Iterator<T> _table_it;
				T _current;
			};
			
			Iterator begin() {
				return Iterator(_archs, 0);
			}

			Iterator end() {
				return Iterator(_archs, _archs.size());
			}

		private:
			std::vector<Archetype*> _archs;
			T current;
		};
	}
}

#endif // !_MEPHISTO_ECS_QUERY_H_INCLUDED
