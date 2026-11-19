namespace mephisto {

	template <typename T>
	SparseSet<T>::SparseSet(size_t capacity, SparseSet<T>::Id max_id)
		: _capacity(capacity),
		_max_id(max_id),
		_card(0)
	{
		_data = new T[max_id];
		_dense = new SparseSet::Id[capacity];
		_sparse = new size_t[max_id];
	}

	template <typename T>
	SparseSet<T>::~SparseSet() {
		delete[] _data;
		delete[] _sparse;
		delete[] _dense;
	}

	template <typename T>
	bool SparseSet<T>::mem(SparseSet<T>::Id id) const {	
		size_t a = _sparse[id];
		return a < _card && id == _dense[a];
	}

	template <typename T>
	T& SparseSet<T>::find(SparseSet<T>::Id id) {
		if (!mem(id)) {
			throw std::out_of_range("This identifier doesn't belong to the set.");
		}
		return _data[_sparse[id]];
	}

	template <typename T>
	void SparseSet<T>::add(SparseSet<T>::Id id, T e) {
		if (mem(id)) {
			return;
		}

		_dense[_card] = id;
		_sparse[id] = _card;
		_data[_card] = e;
		_card++;
	}

	template <typename T>
	bool SparseSet<T>::remove(SparseSet<T>::Id id) {
		if (!mem(id)) {
			return false;
		}
		_card--;
		size_t place = _sparse[id];
		Id last = _dense[_card];
		_sparse[last] = place;
		_dense[place] = last;
		_sparse[id] = _card;
		_data[place] = _data[_card];

		return true;
	}

	template <typename T>
	size_t SparseSet<T>::size() const {
		return _card;
	}
}
