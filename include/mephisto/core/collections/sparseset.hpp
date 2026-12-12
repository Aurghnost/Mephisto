#ifndef _MEPHISTO_COLLECTIONS_SPARSET_H_INCLUDED
#define _MEPHISTO_COLLECTIONS_SPARSET_H_INCLUDED

#include <cstddef>
#include <cstdint>
#include <iterator>
#include <memory>
#include <stdexcept>

namespace mephisto {
/**
 * Sparse set data structure.
 * Each element inside the set must be identified uniquely by an ID.
 * To this unique ID is associated an index.
 * That is, there is an sparse map (sparse : ID -> index)
 * To each index is associated it's ID and eventually data.
 * That is, there are two dense maps :
 * - (dense : index -> ID)
 * - (data : index -> ID)
 */
template <typename T>
class SparseSet {
	template <typename U>
	friend class SparseSet;

   public:
	using MapFunction = void (*)(T*);
	using Id = std::size_t;

	SparseSet() = default;

	template <typename U>
	SparseSet(SparseSet<U>& source);

	template <typename U>
	operator SparseSet<U>() {
		return SparseSet(this);
	}

	SparseSet(std::size_t capacity, SparseSet<T>::Id max_id, std::size_t t_size = sizeof(T));
	~SparseSet();

	//! Is true iff the identifier is in the set
	bool mem(Id id) const noexcept;

	/**
	 * Returns a reference to an element of the sparseset given it's identifier
	 * @warning throw an out_of_range exception if Id is not in the set
	 */
	T* find(Id id);
	T* find(Id id, size_t s);

	/**
	 * Returns a reference to an element of the sparseset given it's index in the sparseset
	 * @warning throw an out_of_range exception if index > size()
	 */
	T* get(std::size_t index);
	T* get(std::size_t index, size_t s);

	/**
	 * Returns the index of the given identifier
	 * @warning throw an out_of_range exception if Id is not in the set
	 */
	std::size_t index(Id id);

	/**
	 * Adds an element in the set with defined associated data
	 * @param id Identifier of the element, should be unique
	 * @param e Element to add in the set
	 * @note do nothing if the element is already in the set
	 */
	void add(Id id, T e) noexcept;

	/**
	 * Adds an element in the set with undefined data
	 * @param id Identifier of the element, should be unique
	 * @note do nothing if the element is already in the set
	 */
	void add_undefined(Id id) noexcept;

	/**
	 * Removes an element of the set
	 * @return true iff the removal is effective, i.e. the element was actually in the set
	 */
	bool remove(Id id) noexcept;
	bool remove(Id id, size_t s) noexcept;

	//! Returns the sparseset's elements count
	size_t size() const noexcept;

	/**
	 * Apply the same function to each element data of the set
	 * @param fun Function to apply
	 */
	void each(MapFunction fun);
	void each(MapFunction fun, size_t s);

	/**
	 * Iterator on the set data.
	 * Each iteration give the next data.
	 * @note because indexes may change when removing elements, the order is undefined
	 */
	class Iterator {
		using iterator_category = std::forward_iterator_tag;
		using difference_type = std::ptrdiff_t;
		using value_type = T;
		using pointer = value_type*;
		using reference = value_type&;

	   public:
		Iterator(SparseSet& ss, std::size_t index) : _ss(ss), _index(index) {};

		reference operator*() const { return _ss.data()[_index]; }

		pointer operator->() { return &(_ss.data())[_index]; }

		Iterator& operator++() {
			_index++;
			return *this;
		}
		Iterator operator++(int) {
			Iterator retvalue = *this;
			++(*this);
			return retvalue;
		}
		bool operator==(Iterator other) const { return _index == other._index; }
		bool operator!=(Iterator other) const { return !(*this == other); }
		bool operator<(Iterator other) const { return _index < other._index; }
		bool operator>(Iterator other) const { return _index > other._index; }

	   private:
		SparseSet& _ss;
		std::size_t _index;
	};

	Iterator begin() { return Iterator(*this, 0); }

	Iterator end() { return Iterator(*this, _card); }
	inline T* data() { return (T*)(_data.get()); }

   private:
	std::shared_ptr<std::byte[]> _data;	 //! Buffer of set's elements
	std::shared_ptr<Id[]> _dense;  //! Associates the element's identifiers to their current index
	std::size_t _capacity;		   //! Size of the _dense and _data buffers
	std::shared_ptr<std::size_t[]>
		_sparse;  //! Associates the current elements index to their identifiers
	Id _max_id;	  //! Maximum identifier in the set, is also the capacity of the _sparse buffer
	std::size_t _card;	//! Count of sparseset's elements
};
}  // namespace mephisto

#include "mephisto/core/collections/sparseset.tpp"

#endif
