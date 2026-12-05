
/**
 * Archetypes : map which associate to a set of components a Archetype => archetypes are a graph whose nodes are components sets
 * The graph is built dynamically during execution
 * Archetype of a components set S : 
 * 	+ store actually each component's data in a table
 * 	+ associates to each possible component C an archetype pointer :
 * 		- if the component belong to S : points to the archetype S \ {C}
 * 		- if the component doesn't belong to S : points to the archetype S U {C}
 */ 


#ifndef _MEPHISTO_ECS_ARCHETYPE_H_INCLUDED
#define _MEPHISTO_ECS_ARCHETYPE_H_INCLUDED

#include <iostream>
#include <any>
#include <unordered_map>
#include <unordered_set>
#include <deque>
#include <meta>
#include <ranges>
#include "mephisto/collections/sparseset.hpp"
#include "mephisto/ecs/types.hpp"
#include "mephisto/ecs/component.hpp"
#include "mephisto/ecs/componentset.hpp"

namespace mephisto {
	class Archetype;

	struct ArchetypeEdge {
		union {
			Archetype * add;
			Archetype * remove;
		};
		bool in; //! Is the component in the current archetype components set
	};

	class Archetypes {
	public:
		using Graph = std::unordered_map<ComponentsSet, Archetype>;

		Archetypes();
		~Archetypes();

		/**
		 * @details Insertion of {S := cset, arch} in the archetypes graph needs :
		 * - to create the archetype with that set of components S :
		 *   + constructing an empty table for each component
		 *   + parsing all components C not in S, if S U {C} has an archetype A in the graph :
		 *   	* add to this an edge of type "add" with value A 
		 *   	* add to A an edge of type "remove" with value this
		 *   + parsing all components C in S, if S \ {C} has an archetype A in the graph :
		 *   	* add to this an edge of type "remove" with value A
		 *   	* add to A an edge of type "add" with value this
		 * - to insert the constructed archetype in the unordered_map
		 *
		 * When constructing the archetype, if the graph is modified, one must ensures
		 * the archetype is actually inserted into the hashtable next.
		 *
		 * SOLUTION: adding all arcs to the constructed archetype without modifying the graph 
		 * and only when adding the archetype to the graph one may adds the reverse arcs,
		 * checking if everything match
		 */
		Archetype* add(const ComponentsSet& tagset);

		Archetype* get(const ComponentsSet& tagset);

		bool contains(const ComponentsSet& tagset);

		std::size_t size() const;

		/**
		 * TODO:
		 * Iterator on the archetypes lattice, starting at a node and iterating over it and it's parents 
		 * recursively up to the lattice maximum or root nodes (that is, archetypes with no entities nor parents)
		 * @note The lattice maximum is the archetype with all components, the lattice minimum is the archetype with no components at all
		 *
		 * The iterator returns an archetype.
		 * To actually get value, one must then iterates on archetypes
		 */
		class Iterator {
			using iterator_category = std::forward_iterator_tag;
			using difference_type = std::ptrdiff_t;
			using value_type = Archetype;
			using pointer = value_type*;
			using reference = value_type&;
		public:

			Iterator(Archetype* current);

			reference operator*() const {
				return *_current;
			}

			pointer operator->() {
				return _current;
			}

			// Issue : 
			// the iterator must not iterates twice on the same archetype and thus must memoize in some memory efficient way 
			// the already seen archetypes
			// Issue is the archetypes are identified by a components set. One wants a more O(1) solution
			// Naive: just use basic graph parsing algorithm with a visited hashtable
			Iterator& operator++();
			
			Iterator operator++(int) {
				Iterator retvalue = *this;
				++(*this);
				return retvalue;
			}

			bool operator==(Iterator other) const {return _current == other._current;}
			bool operator!=(Iterator other) const {return !(*this == other);}

		private:
			Archetype* _current;

			std::unordered_set<Archetype*> _visited;
			std::deque<Archetype*> _stack;
		};
		
		template <typename T>
		Iterator begin();

		Iterator begin(ComponentsSet tagset) {
			if (!_nodes.contains(tagset)) {
				return end();
			}
			return Iterator(&_nodes[tagset]);
		}

		Iterator end() {
			return Iterator(nullptr);
		}

		friend std::ostream & operator<<(std::ostream& out, const Archetypes& arch);

	private:
		/**
		 */
		void add_reverse_edges(Archetype* base_node);
		Graph _nodes;
	}; 

	class Archetype {
	public:
		friend class Archetypes;
		/**
		 * Table::Id is exactly combination of Entity::indice and Entity::version
		 */
		using Table = SparseSet<std::any>;

		constexpr static std::size_t default_table_capacity = 1 << 20;
		constexpr static Table::Id default_table_max_id = 1 << 20;

		Archetype() = default;

		/**
		 * Construct a new archetype given a archetypes graph whose is associated a components set 
		 * @param[in] nodes archetypes graph
		 * @param cs Component set associated to the new archetype
		 *
		 * @warning The archetype get arcs to some graph's nodes, but the graph's other nodes don't know this archetype
		 * One must use Archetypes::add(ComponentsSet) to effectively construct new graph archetype nodes
		 */
		Archetype(Archetypes::Graph& nodes, ComponentsSet cs);
		~Archetype() {}

		ArchetypeEdge edge(ComponentTag::Value ctag) {
			return _edges[ctag];
		}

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
		void set(Table::Id entry, const C data);

		/**
		 * Set a component's data of one of the archetype's rows 
		 * @param entry Identifier of the row to modify
		 * @param ctag Component tag to identify the column 
		 * @param Address of the data 
		 * @param Number of bytes of the data to write
		 *
		 * @warning this is an untyped version of set<C>(Table::Id, const C)
		 * Don't use this if you can make another way
		 */
		// void set(Table::Id entry, ComponentTag ctag, void* src, std::size_t nbytes);

		/**
		 * Move a row from the archetype to another :
		 * - if C belongs to the archetype's scheme, the component is removed of the row
		 *   and the row is moved down in the lattice
		 * - if C doesn't belong to the archetype's scheme, the component is added to the row 
		 *   and the row is moved up in the lattice
		 */
		template <typename C>
		void move(Table::Id entry);

		template <typename T>
		void add(Table::Id entry, T data);

		std::size_t acquire_from(Archetype& src, Archetype::Table::Id entry, ComponentTag::Value diff_tag);

		/**
		 * get<T>(entry) is a object of type T for which all fields F is a pointer
		 * to the component data corresponding to *type(F) in the row entry
		 */
		template <typename T>
		T get(Table::Id entry);

		// TODO:
		void remove(Table::Id entry);

		template <typename T>
		class Iterator {
			using iterator_category = std::forward_iterator_tag;
			using difference_type = std::ptrdiff_t;
			using value_type = T;
			using pointer = value_type*;
			using reference = value_type&;
		public:

			Iterator(Archetype* arch, Table::Id index) : 
				_arch(arch), 
				_index(index)
			{
				if (arch != nullptr) {
					_current = _arch->get<T>(_index);
				}
			};

			value_type operator*() const {
				return _current;
			}

			Iterator& operator++() {
				_index++;
				_current = _arch->get<T>(_index);
				return *this;
			}

			Iterator operator++(int) {
				Iterator retvalue = *this;
				++(*this);
				return retvalue;
			}

			bool operator==(Iterator other) const {return _arch == other._arch && (_arch == nullptr || _index == other._index);}
			bool operator!=(Iterator other) const {return !(*this == other);}
		private:
			Archetype* _arch;
			Table::Id _index;
			T _current;
		};

		template <typename T>
		Iterator<T> begin() {
			return Iterator<T>(this, 0);
		}

		template <typename T>
		Iterator<T> end() {
			return Iterator<T>(this, _size);
		}

		Table::Id size() const;
		ComponentTag::Value col_count() const;
		std::unordered_map<ComponentTag::Value, Table>& data();

		const ComponentsSet tagset; //! Components Set

		friend std::ostream & operator<<(std::ostream& out, const Archetype& arch);
	private:
		/**
		* Stores in an array components of a given type.
		* For performance reasons, each component data must be stored consecutively in memory
		* One may use a SparseSet data structure to add/remove an entity to a component table in O(1).
		* The most important is to have component data wlanguageith fixed index in all tables, that is having 
		* sparseset indexed by entities ID and having as data their components
		* The main issue is we don't know the components set type at compile-time.
		* So template on SparseSet class is impossible.
		* One need to implement dynamically typed sparseset.
		*/
		std::unordered_map<ComponentTag::Value, Table> _data; //! Components data tables
		std::array<ArchetypeEdge, ComponentTag::max> _edges; //! Edges to other archetypes
		Table::Id _size; //! Count of elements inside the archetype
		ComponentTag::Value _col_count; //! Number of components stored in the archetype
		
		void set(Archetype::Table::Id entry, ComponentTag::Value ctag, void * data_ptr, size_t data_size);
	};
	
	std::ostream & operator<<(std::ostream& out, const Archetypes& graph);
	std::ostream & operator<<(std::ostream& out, const Archetype& arch);
}

#include "mephisto/ecs/archetype.tpp"

#endif
