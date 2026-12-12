
/**
 * Archetypes : map which associate to a set of components a Archetype => archetypes are a graph
 * whose nodes are components sets The graph is built dynamically during execution Archetype of a
 * components set S :
 * 	+ store actually each component's data in a table
 * 	+ associates to each possible component C an archetype pointer :
 * 		- if the component belong to S : points to the archetype S \ {C}
 * 		- if the component doesn't belong to S : points to the archetype S U {C}
 */

#ifndef _MEPHISTO_ECS_ARCHETYPE_H_INCLUDED
#define _MEPHISTO_ECS_ARCHETYPE_H_INCLUDED

#include <any>
#include <deque>
#include <iostream>
#include <meta>
#include <new>
#include <ranges>
#include <unordered_map>
#include <unordered_set>
#include <utility>

#include "mephisto/core/collections/slotmap.hpp"
#include "mephisto/core/collections/sparseset.hpp"
#include "mephisto/core/ecs/component.hpp"
#include "mephisto/core/ecs/componentset.hpp"
#include "mephisto/core/ecs/types.hpp"

namespace mephisto {
namespace ecs {
class Archetype;
/**
 * Archetypes is an Archetype container.
 * It stores the archetypes in an hash table [_nodes] for fast access
 *
 * One important goal is, given an archetype with components set S,
 * to retrieve all archetypes with components set R such that R >= S.
 *
 * To achieve this goal, the used data structure is a reverted index on components tags.
 * To each component tag is associated the set of archetypes whose components set contains it
 * [components_map] The set is represented using a dense bitset [std::bitset<max>]. To achieve this,
 * an identifier is assigned to each archetype using a slotmap [_id_pool] Thus, one needs a map to
 * get the actual Archetype given it's slotmap identifier It's done using an array [_archetypes]
 *
 * @warning [Archetypes::max] is the maximum number of differents archetypes usable at the same time
 *
 * ISSUE:
 * As archetypes are not currently removed when they contains 0 entities,
 * the archetypes count will exceed very fast the maximum number of different archetypes
 */
class Archetypes {
   public:
	using Graph = std::unordered_map<ComponentsSet, Archetype>;	 //! Hashtable data structure used
																 //! to store Archetypes
	using Id = SlotMap::Slot;
	static constexpr int max = 64;	//! Maximum number of different archetypes

	Archetypes();
	~Archetypes();

	/**
	 * Add an archetype to all archetypes, given it's components set
	 */
	Archetype& add(const ComponentsSet& tagset);

	/**
	 * Remove an archetype from all archetypes, given it's components set
	 */
	void remove(const ComponentsSet& tagset);

	/**
	 * @return an archetype given it's componentset, nullptr if doesn't exist
	 */
	Archetype& get(const ComponentsSet& tagset);

	/**
	 * @return an archetype given it's identifier, nullptr if doesn't exist
	 */
	Archetype& get(Archetypes::Id id);

	/**
	 * @return an array of pointers to all given archetype identifiers.
	 * @note Non existent identifiers are ignored
	 */
	std::vector<Archetype*> get(const std::bitset<max>& archs_ids);

	//! Is [true] iff there exists an archetype with given components set in the archetypes
	bool contains(const ComponentsSet& tagset);

	//! Number of archetypes
	std::size_t size() const;

	friend std::ostream& operator<<(std::ostream& out, const Archetypes& arch);

	std::array<std::bitset<max>, ComponentTag::max>
		components_map;	 //! Map each component to all archetypes containing it
   private:
	SlotMap _id_pool;  //! Stores the archetypes Ids with a capacity of Archetypes::max elements
	std::array<Archetype*, max> _archetypes;  //! Map each archetype Id to the real archetype
	Graph _nodes;							  //! Associates to each components set it's archetype
};

/**
 * Archetype is a storage of a set components data.
 * It can be view as table of the ECS database. The table schema is the set of components.
 * It has entities ID as primary key associated to their components data.
 * The association of rows/ID is done with sparsesets data structures.
 * Each table column is a sparseset associating ID to the component.
 * The separation allows to store only used components of entities during parsing of archetype's
 * scheme subset.
 */
class Archetype {
   public:
	friend class Archetypes;
	/**
	 * Table::Id is exactly combination of Entity::indice and Entity::version
	 */
	using Table = SparseSet<std::byte>;

	constexpr static std::size_t default_table_capacity = 1 << 20;
	constexpr static Table::Id default_table_max_id = 1 << 20;

	Archetype() = default;

	/**
	 * Construct a new archetype given a archetypes graph whose is associated a components set
	 * @param[in] nodes archetypes graph
	 * @param cs Component set associated to the new archetype
	 *
	 * @warning The archetype get arcs to some graph's nodes, but the graph's other nodes don't know
	 * this archetype One must use Archetypes::add(ComponentsSet) to effectively construct new graph
	 * archetype nodes
	 */
	Archetype(Archetypes::Id id, ComponentsSet cs);
	~Archetype();

	/**
	 * Add an row to the archetype with undefined values.
	 * @param entry Identifier of the row to add
	 */
	std::size_t add_undefined(Table::Id entry);

	/**
	 * Set a component's data of one of the archetype's rows
	 * @param entry Identifier of the row to modify
	 * @param data Column data
	 */
	template <typename C>
	C& set(Table::Id entry, const C data);

	/**
	 * Set a component's data of one of the archetype's rows
	 * The component is constructed in-place
	 * @param entry Identifier of the row to modify
	 * @param args Arguments of the C constructor
	 */
	template <typename C, typename... Args>
	C& set(Table::Id entry, Args&&... args);

	/**
	 * Fetch a component's data of one of the archetype's rows
	 * @param entry Identifier of the row to modify
	 * @param data Column data
	 */
	template <typename T>
	T& find(Table::Id entry);

	/**
	 * Fetch a component's data of one of the archetype's rows
	 * @param index Row Index
	 * @param data Column data
	 */
	template <typename T>
	T& get(size_t index);

	/**
	 * Move an entity from an archetype with set S to this archetype.
	 * @param[in, out] src Source archetype from which the moved entity is taken
	 * @param entry ID of the entity to move
	 * @param diff_tag component C s.t. this archetype with scheme S' is s.t. S' = S\{C} or S' = S U
	 * C
	 * @pre If this archetype has set S', it must be that S' = S\{C} or S' = S U C
	 */
	std::size_t acquire_from(Archetype& src, Archetype::Table::Id entry,
							 ComponentTag::Value diff_tag);

	/**
	 * Remove and destruct an entity from the archetype.
	 */
	void kill(Table::Id entity);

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
		Iterator(Archetype* arch, Table::Id index) : _arch(arch), _index(index) {
			if (_arch != nullptr && index < _arch->size()) get_all();
		};

		value_type operator*() const { return _current; }

		Iterator& operator++() {
			_index++;
			if (_index < _arch->size()) {
				get_all();
			}
			return *this;
		}

		Iterator operator++(int) {
			Iterator retvalue = *this;
			++(*this);
			return retvalue;
		}

		bool operator==(Iterator other) const {
			return _arch == other._arch && (_arch == nullptr || _index == other._index);
		}
		bool operator!=(Iterator other) const { return !(*this == other); }

	   private:
		Archetype* _arch;
		Table::Id _index;
		value_type _current;

		template <typename C>
		void get_one(C*& value) {
			value = &_arch->get<C>(_index);
		}
		void get_all() {
			std::apply([this](auto&... values) { (get_one(values), ...); }, _current);
		}
	};

	template <typename... Args>
	Iterator<Args...> begin() {
		return Iterator<Args...>(this, 0);
	}

	template <typename... Args>
	Iterator<Args...> end() {
		return Iterator<Args...>(this, _size);
	}

	//! Number of rows of the archetype, that is the number of entities data stored
	Table::Id size() const;

	//! Cardinal of the components set
	ComponentTag::Value col_count() const;
	std::unordered_map<ComponentTag::Value, Table>& data();

	const ComponentsSet tagset;	 //! Components Set

	friend std::ostream& operator<<(std::ostream& out, const Archetype& arch);

   private:
	/**
	 * Stores in an array components of a given type.
	 * For performance reasons, each component data must be stored consecutively in memory
	 * One may use a SparseSet data structure to add/remove an entity to a component table in O(1).
	 * The most important is to have component data with fixed index in all tables, that is
	 * having sparseset indexed by entities ID and having as data their components The main issue is
	 * we don't know the components set type at compile-time. So template on SparseSet class is
	 * impossible.
	 */
	std::unordered_map<ComponentTag::Value, Table> _data;  //! Components data tables
	Table::Id _size;				 //! Count of elements inside the archetype
	ComponentTag::Value _col_count;	 //! Number of components stored in the archetype
	Archetypes::Id _id;	 //! Unique ID of the archetype allowing it to be used in a Archetypes set

	/**
	 * Set a component's data of one of the archetype's rows
	 * @param entry Identifier of the row to modify
	 * @param ctag Component tag to identify the column
	 * @param data_ptr Address of the data
	 * @param data_size Number of bytes of the data to write
	 *
	 * @warning this is an untyped version of set<C>(Table::Id, const C)
	 * Don't use this if you can make another way
	 */
	void set(Archetype::Table::Id entry, ComponentTag::Value ctag, void* data_ptr,
			 size_t data_size);

	/**
	 * Remove an entity from the table.
	 * @warning The destructor is not call.
	 * This may cause memory leak if not use after destructing the removed entity
	 */
	void remove(Table::Id entry);
};

std::ostream& operator<<(std::ostream& out, const Archetypes& graph);
std::ostream& operator<<(std::ostream& out, const Archetype& arch);
}  // namespace ecs
}  // namespace mephisto

#include "mephisto/core/ecs/archetype.tpp"

#endif
