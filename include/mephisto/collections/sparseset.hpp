#ifndef _MEPHISTO_COLLECTIONS_SPARSET_H_INCLUDED
#define _MEPHISTO_COLLECTIONS_SPARSET_H_INCLUDED

#include <cstdint>
#include <cstddef>
#include <iterator>
#include <stdexcept>

namespace mephisto {

	/**
	 * Sparse set data structure
	 */ 
	template <typename T>
	class SparseSet {
		public:
			using Id = size_t;

			SparseSet(size_t capacity, SparseSet<T>::Id max_id);
			~SparseSet();

			//! Is true iff the identifier is in the set
			bool mem(Id id) const;

			/** 
			 * Returns a reference to an element of the sparseset given it's identifier
			 * @warning throw an out_of_range exception if Id is not in the set
			 */
			T& find(Id id);

			/**
			 * Adds an element in the set
			 * @param id Identifier of the element, should be unique
			 * @param e Element to add in the set
			 */
			void add(Id id, T e);

			/** 
			 * Removes an element of the set
			 * @return true iff the removal is effective, i.e. the element was actually in the set
			 */
			bool remove(Id id);

			//! Returns the sparseset's elements count
			size_t size() const;

			class Iterator {
				using iterator_category = std::forward_iterator_tag;
				using difference_type = std::ptrdiff_t;
				using value_type = T;
				using pointer = value_type*;
				using reference = value_type&;
			public:

				Iterator(SparseSet& ss, Id index) : _ss(ss), _index(index) {
				};

				reference operator*() const {
					return _ss._data[_index];
				}

				pointer operator->() {
					return &_ss._data[_index];
				}

				Iterator& operator++() {
					_index++;
					return *this;
				}
				Iterator operator++(int) {
					Iterator retvalue = *this;
					++(*this);
					return retvalue;
				}
				bool operator==(Iterator other) const {return _index == other._index;}
				bool operator!=(Iterator other) const {return !(*this == other);}
				bool operator<(Iterator other) const {return _index < other._index;}
				bool operator>(Iterator other) const {return _index > other._index;}
			private:
				SparseSet& _ss;
				Id _index;
			};

			Iterator begin() {
				return Iterator(*this, 0);
			}

			Iterator end() {
				return Iterator(*this, _card);
			}
		private:
			T * _data; //! Buffer of set's elements
			Id * _dense; //! Associates the element's identifiers to their current index
			size_t _capacity; //! Size of the _dense and _data buffers
			size_t * _sparse; //! Associates the current elements index to their identifiers
			Id _max_id; //! Maximum identifier in the set, is also the capacity of the _sparse buffer 
			size_t _card; //! Count of sparseset's elements

	};
}

#include "mephisto/collections/sparseset.tpp"

#endif
