#ifndef _MEPHISTO_ECS_ENTITYMANAGER_H_INCLUDED
#define _MEPHISTO_ECS_ENTITYMANAGER_H_INCLUDED

#include <cstdint>
#include <functional>

#include "mephisto/collections/slotmap.hpp"
#include "mephisto/ecs/archetype.hpp"

namespace mephisto {
	using Entity = SlotMap::Slot;

	struct EntityRecord {
		Archetype * arch; //! Archetype which contains the entity's data
		Archetype::Table::Id entry; //! Index of the entity's data in the archetype tables
	};

	class EntityManager {
	public:
		EntityManager() :
			_id_pool(1000)
		{
		}
		~EntityManager() {}

		Entity add_entity(ComponentsSet cset);

		Entity add_entity();

		bool mem(Entity id) const noexcept {
			return _id_pool.mem(id);
		}

		std::size_t size() const noexcept {
			return _id_pool.size();
		}

		template <typename T>
		class Iterator {
			using iterator_category = std::forward_iterator_tag;
			using difference_type = std::ptrdiff_t;
			using value_type = T;
			using pointer = value_type*;
			using reference = value_type&;
		public:

			Iterator(EntityManager& em, Archetypes::Iterator nodes_it, Archetype::Iterator<T> table_it) : 
				_em(em),
				_table_it(table_it),
				_nodes_it(nodes_it)
			{
			};

			value_type operator*() const {
				return *_table_it;
			}

			Iterator& operator++() {
				_table_it++;
				while (_table_it == (*_nodes_it).end<T>()) {
					_nodes_it++;
					if (_nodes_it == _em._archetypes.end()) {
						return *this;
					}
					_table_it = (*_nodes_it).begin<T>();
				}
				return *this;
			}

			Iterator operator++(int) {
				Iterator retvalue = *this;
				++(*this);
				return retvalue;
			}

			bool operator==(Iterator other) const {
				return  _nodes_it == other._nodes_it && (_nodes_it == _em._archetypes.end() || _table_it == other._table_it);
			}
			bool operator!=(Iterator other) const {return !(*this == other);}
		private:
			EntityManager &_em;
			Archetype::Iterator<T> _table_it;
			Archetypes::Iterator _nodes_it;
		};

		template <typename T>
		Iterator<T> begin() {
			Archetypes::Iterator nodes_it = _archetypes.begin<T>();
			auto arch = &(*nodes_it);
			auto table_it = arch->begin<T>();
			return Iterator<T>(*this, nodes_it, table_it);
		}

		template <typename T>
		Iterator<T> end() {
			Archetype::Iterator<T> it(nullptr, 0);
			return Iterator<T>(*this, _archetypes.end(), it);
		}

		template <typename C>
		Archetype * add_component(Entity id, C component) {
			Archetype* to = add_component_undefined<C>(id);
			to->set<C>(id.indice, component);
			return to;
		}

		template <typename C>
		Archetype* add_component_undefined(Entity id) {
			auto ctag = TypeInfo::from<C>()->tag.value();
			return add_component_undefined(id, ctag);
		}

		Archetype * add_component_undefined(Entity id, ComponentTag::Value ctag);

		template <typename C>
		void remove_component(Entity id) {
			auto ctag = TypeInfo::from<C>()->tag.value();
			remove_component(id, ctag);
		}

		void remove_component(Entity id, ComponentTag::Value ctag);

		EntityRecord& record(Entity id) {
			return _entities[id];
		}

		Archetypes& archetypes() {
			return _archetypes;
		}

		std::unordered_map<Entity, EntityRecord>& entities() {
			return _entities;
		}

	private:
		SlotMap _id_pool;
		std::unordered_map<Entity, EntityRecord> _entities;
		Archetypes _archetypes;
	};
}
template <>
struct std::hash<mephisto::EntityRecord> {
	std::size_t operator()(const mephisto::EntityRecord& rec) const noexcept {
		return std::hash<mephisto::Archetype*>{}(rec.arch) ^ std::hash<mephisto::Archetype::Table::Id>{}(rec.entry);
	}
};

#endif
