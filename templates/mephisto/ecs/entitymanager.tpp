
namespace mephisto {
	namespace ecs {
		template <typename C>
		Entity& Entity::add(C component) {
			add<C>();
			Archetype * to = _em.record(_id).arch;
			to->set<C>(_id.indice, component);
			return *this;
		}

		template <typename C>
		Entity& Entity::add() {
			auto ctag = TypeInfo::from<C>()->tag.value();
			return add(ctag);
		}
		
		template <typename C>
		Entity& Entity::remove() {
			auto ctag = TypeInfo::from<C>()->tag.value();
			return remove(ctag);
		}


		template <typename T>
		Query<T> EntityManager::query() {
			std::bitset<Archetypes::max> archs;
			archs.set();

			constexpr auto ctx =
					std::meta::access_context::unchecked();
			template for (constexpr auto field :
					std::define_static_array(std::meta::nonstatic_data_members_of(^^T, ctx))) 
			{
				using FieldType = typename[:std::meta::type_of(field):];
				using PointeeType = std::remove_pointer_t<FieldType>;

				TypeId ti = TypeInfo::from<PointeeType>();
				ComponentTag::Value ctag = ti->tag.value();

				archs &= archetypes._components_map[ctag];
			}
			return Query<T>(archetypes.get(archs));
		}
	}
}
