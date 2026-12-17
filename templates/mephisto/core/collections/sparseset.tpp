#include <cstring>
#include <iostream>

namespace mephisto {

template <typename T>
SparseSet<T>::SparseSet(std::size_t capacity, SparseSet<T>::Id max_id, std::size_t t_size)
	: _data(new std::byte[max_id * t_size]),
	  _dense(new SparseSet::Id[capacity]),
	  _capacity(capacity),
	  _sparse(new std::size_t[max_id]),
	  _max_id(max_id),
	  _card(0) {}

template <typename T>
SparseSet<T>::~SparseSet() {}

template <typename T>
bool SparseSet<T>::mem(SparseSet<T>::Id id) const noexcept {
	std::size_t a = _sparse[id];
	return a < _card && id == _dense[a];
}

template <typename T>
T* SparseSet<T>::find(SparseSet<T>::Id id) {
	if (!mem(id)) {
		throw std::out_of_range("This identifier doesn't belong to the set.");
	}
	return get(_sparse[id]);
}

template <typename T>
T* SparseSet<T>::find(SparseSet<T>::Id id, size_t s) {
	if (!mem(id)) {
		throw std::out_of_range("This identifier doesn't belong to the set.");
	}
	return &(((std::byte*)data())[_sparse[id] * s]);
}

template <typename T>
std::size_t SparseSet<T>::index(SparseSet<T>::Id id) {
	if (!mem(id)) {
		throw std::out_of_range("This identifier doesn't belong to the set.");
	}
	return _sparse[id];
}

template <typename T>
T* SparseSet<T>::get(std::size_t index) {
	return data() + index;
}

template <typename T>
T* SparseSet<T>::get(std::size_t index, size_t s) {
	std::byte* raw = (std::byte*)data();
	std::byte* elt_ptr = &(raw[index * s]);
	return (T*)elt_ptr;
}

template <typename T>
void SparseSet<T>::add(SparseSet<T>::Id id, T e) noexcept {
	if (mem(id)) {
		return;
	}

	_dense[_card] = id;
	_sparse[id] = _card;
	T* ptr = get(_card);
	*ptr = e;
	_card++;
}

template <typename T>
void SparseSet<T>::add_undefined(Id id) noexcept {
	if (mem(id)) {
		return;
	}

	_dense[_card] = id;
	_sparse[id] = _card;
	_card++;
}

template <typename T>
bool SparseSet<T>::remove(SparseSet<T>::Id id) noexcept {
	return remove(id, sizeof(T));
}

template <typename T>
bool SparseSet<T>::remove(SparseSet<T>::Id id, size_t s) noexcept {
	if (!mem(id)) {
		return false;
	}
	_card--;
	std::size_t place = _sparse[id];
	Id last = _dense[_card];
	_sparse[last] = place;
	_dense[place] = last;
	_sparse[id] = _card;
	void* place_ptr = get(place, s);
	void* card_ptr = get(_card, s);
	memcpy(place_ptr, card_ptr, s);

	return true;
}

template <typename T>
std::size_t SparseSet<T>::size() const noexcept {
	return _card;
}

template <typename T>
void SparseSet<T>::each(MapFunction fun) {
	each(fun, sizeof(T));
}

template <typename T>
void SparseSet<T>::each(MapFunction fun, size_t s) {
	for (size_t index = 0; index < size(); index++) {
		fun(get(index, s));
	}
}

template <typename T>
template <typename U>
SparseSet<T>::SparseSet(SparseSet<U>& source)
	: _data(source._data),
	  _dense(source._dense),
	  _capacity(source._capacity),
	  _sparse(source._sparse),
	  _max_id(source._max_id),
	  _card(source._card) {}
}  // namespace mephisto
