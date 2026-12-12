#ifndef _MEPHISTO_ECS_QUERY_H_INCLUDED
#define _MEPHISTO_ECS_QUERY_H_INCLUDED

#include "mephisto/core/collections/slotmap.hpp"
#include "mephisto/core/ecs/archetype.hpp"
#include "mephisto/core/ecs/world.fwd.hpp"

namespace mephisto {
namespace ecs {
/**
 * World queries allow to fetch entities given their properties.
 * For now, queries can only select entities those components set is supset of a given set.
 */
class Query {
   public:
	using Id = SlotMap::Slot;

	/**
	 * A query allows to compute only one time a query.
	 * If the cache is marked as dirty, it must be recomputed.
	 * It means that some entities either:
	 * - are cached but do not correspond to the query request anymore
	 * - corresponds to the query request but aren't cached
	 *
	 */
	class Cache {
	   public:
		Cache() = default;
		Cache(const Cache& c) = default;
		Cache(std::vector<Archetype*> archs) : _archs(archs) {}
		~Cache() = default;

		template <typename... Args>
		class Iterator {
			using iterator_category = std::forward_iterator_tag;
			using difference_type = std::ptrdiff_t;
			using value_type = std::tuple<Args*...>;
			using pointer = value_type*;
			using reference = value_type&;

		   public:
			Iterator(const Iterator& it) = default;
			Iterator() = default;
			Iterator(const std::vector<Archetype*>& archs, std::size_t indice)
				: _archs(archs), _indice(indice) {
				if (_indice < archs.size()) {
					_table_it = archs[_indice]->begin<Args...>();
					while (_table_it == _archs[_indice]->end<Args...>()) {
						_indice++;
						if (_indice == _archs.size()) {
							return;
						}
						_table_it = _archs[_indice]->begin<Args...>();
					}
					_current = *_table_it;
				}
			}

			value_type operator*() const { return _current; }

			pointer operator->() { return &_current; }

			Iterator& operator++() {
				_table_it++;
				while (_table_it == _archs[_indice]->end<Args...>()) {
					_indice++;
					if (_indice == _archs.size()) {
						return *this;
					}
					_table_it = _archs[_indice]->begin<Args...>();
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
				return _indice == other._indice && _archs == other._archs &&
					   (_indice == _archs.size() || _table_it == other._table_it);
			}
			bool operator!=(Iterator other) const { return !(*this == other); }

		   private:
			const std::vector<Archetype*>& _archs;
			std::size_t _indice;
			Archetype::Iterator<Args...> _table_it;
			value_type _current;
		};

		template <typename... Args>
		Iterator<Args...> begin() {
			return Iterator<Args...>(_archs, 0);
		}

		template <typename... Args>
		Iterator<Args...> end() {
			return Iterator<Args...>(_archs, _archs.size());
		}

		bool dirty() const { return false; }

		std::size_t size() const { return _archs.size(); }

		Archetype* archetype(std::size_t index) { return _archs[index]; }

	   private:
		std::vector<Archetype*> _archs;
	};

	Query(ComponentsSet tagset, Id id) : tagset(tagset), _id(id) {}
	~Query() = default;

	// TODO: cleaning this query cache building API to make it easy to manipulate
	Cache& build(World& world);
	template <typename... Args, typename Callback>
	void foreach (World& world, Callback && callback) {
		Cache& qc = build(world);
		for (auto qit = qc.begin<Args...>(); qit != qc.end<Args...>(); qit++) {
			std::apply(callback, *qit);
		}
	}
	ComponentsSet tagset;  //! Components Set on which the query request as a minimum

	Id id() const noexcept { return _id; }

   private:
	Id _id;	 //! ID of the query in the World allowing fast manipulation
};
}  // namespace ecs
}  // namespace mephisto

#endif	// !_MEPHISTO_ECS_QUERY_H_INCLUDED
