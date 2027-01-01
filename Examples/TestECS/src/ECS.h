#ifndef _ECS_H_
#define _ECS_H_

#include <cstdint> //uint64+t, uint8_t
#include <cstddef> //size_t
#include <cassert>
#include <string> //std::string
#include <set> //std::set
#include <vector>
#include <unordered_map> //std::unordered_map

namespace ECSTech
{
    using entity_id_t = uint64_t;
    using component_type_id_t = uint8_t;
    using archetype_t = uint64_t;                                // 64 bits for an archetype
    const uint8_t MAX_COMPONENT_TYPES = sizeof(archetype_t) * 8; // 64
    const size_t DEFAULT_MAX_ENTITIES = 1024;

    struct ComponentMeta
    {
    protected:
        component_type_id_t id_;
        std::string name_;
        size_t data_size_;

    public:
        inline component_type_id_t ID() { return id_; }
        inline size_t DataSize() { return data_size_; }
        inline std::string &Name() { return name_; }
    };

    template <typename T>
    struct Component : public ComponentMeta
    {

    public:
        Component(component_type_id_t newid)
        {
        id_ = newid;
        data_size_ = sizeof(T);
        // std::cout << "Component id is " << (int)id << " and data size is " << data_size << std::endl;
        }
    };

    //Fwd declare Archetype, just for the pointer usage in GetSuperArchetypes
    class Archetype;

    //A CRTP interface for an ECS implementation
    template <typename Derived, typename ArchetypeType>
    class ECSBase
    {
        private:
            inline Derived *derived()
            {
                return static_cast<Derived *>(this);
            }
        protected:
            size_t max_entities_;
            size_t num_entities_;
            // for assigning the next entity id.
            entity_id_t current_entity_id_ = 0;
            // for assigning the next component type id.
            component_type_id_t current_component_type_id_ = 0;  
            uint8_t used_component_types = 0;
            // Array of which components an entity has.
            archetype_t *entity_index_;
            // Map of archetypes.
            std::unordered_map<archetype_t, ArchetypeType> archetype_map_;
            // Array of component type pow^2 to component metadata
            ComponentMeta component_types_[MAX_COMPONENT_TYPES];
            bool component_types_registered_[MAX_COMPONENT_TYPES] = {};

            static component_type_id_t NextComponentTypeID()
            {
                static size_t next_component_type_id = 0;
                assert(next_component_type_id < MAX_COMPONENT_TYPES);
                return static_cast<component_type_id_t>(
                    next_component_type_id++);
            }

            template <class ComponentType>
            component_type_id_t GetOrCreateComponentTypeID()
            {
                static component_type_id_t s_componentId =
                    NextComponentTypeID();
                return s_componentId;
            }

            ArchetypeType &CreateArchetype(archetype_t archetype)
            {
                return derived()->CreateArchetype(archetype);
            }


        public:
            //Constructor
            ECSBase(size_t max_entities = DEFAULT_MAX_ENTITIES)
                : max_entities_(max_entities), num_entities_(0)
            {
                entity_index_ = new archetype_t[max_entities_];
                // This is probably a good start, but you can have
                // far more archetypes than the number of component types.
                archetype_map_.reserve(MAX_COMPONENT_TYPES);
            }
            ECSBase() : ECSBase(DEFAULT_MAX_ENTITIES) {}
            //Destructor
            virtual ~ECSBase()
            {
                delete[] entity_index_;
            }

            // Is an id a possible valid entity ID?
            bool IsValidID(entity_id_t id)
            {
                return derived()->IsValidID(id);
            }
            bool Exists(entity_id_t id)
            {
                return derived()->Exists(id);
            }

            size_t Count()
            {
            return num_entities_;
            }

            size_t NumArchetypes()
            {
                return archetype_map_.size();
            }

            // This has to be public so the Iterator can acces it, unless
            // we do some interesting stuff with friend classes.
            size_t GetSuperArchetypes(archetype_t archetype, std::vector<ArchetypeType *> *result)
            {
                return derived()->GetSuperArchetypes(archetype, result);
            }

            entity_id_t CreateEntity()
            {
                return derived()->CreateEntity();
            }

            size_t RemoveEntity(entity_id_t entity)
            {
                return derived()->RemoveEntity(entity);
            }

            ArchetypeType &GetArchetype(archetype_t archetype)
            {
                return derived()->GetArchetype(archetype);
            }

            ArchetypeType &GetEntityArchetype(entity_id_t entity)
            {
                return derived()->GetEntityArchetype(entity);
            }

            // Gets or creates a component type.
            // TODO this has to be public so that Query can access it.
            template <class ComponentType>
            component_type_id_t GetComponentType()
            {
                return derived()->template GetComponentType<ComponentType>();
            }

            template <class ComponentType>
            ComponentMeta &GetComponentMeta()
            {
                return derived()->template GetComponentMeta<ComponentType>();
            }

            template <class ComponentType>
            archetype_t AddComponent(entity_id_t entity, ComponentType &component)
            {
                return derived()->template AddComponent<ComponentType>(entity, component);
            }

            template <class ComponentType>
            bool HasComponent(entity_id_t entity)
            {
                return derived()->template HasComponent<ComponentType>(entity);
            }

            template <class ComponentType>
            ComponentType *const GetComponent(entity_id_t entity)
            {
                return derived()->template GetComponent<ComponentType>(entity);
            }

            template <class ComponentType>
            archetype_t RemoveComponent(entity_id_t entity, ComponentType &component)
            {
                return derived()->template RemoveComponent<ComponentType>(entity, component);
            }
    };

    template <typename Derived, typename ECSBaseType,typename ArchetypeType>
    class QueryBase
    {
        private:
        inline Derived *derived()
        {
            return static_cast<Derived *>(this);
        }
        protected:
        ECSBaseType *ecs_;
        archetype_t current_archetype_t_;
        ArchetypeType *current_archetype_;
        
        public:
        QueryBase(ECSBaseType *ecs)
            : ecs_(ecs), current_archetype_t_(0), current_archetype_(nullptr)
        {}
        ArchetypeType *GetArchetype()
        {
            return current_archetype_;
        }
        QueryBase<Derived, ECSBaseType, ArchetypeType> &Reset()
        {
            current_archetype_t_ = 0;
            current_archetype_ = nullptr;
            return *this;
        }
        template <class ComponentType>
        QueryBase<Derived, ECSBaseType, ArchetypeType> &With()
        {
            return derived()->template With<ComponentType>();
        }

        std::set<entity_id_t> &Execute()
        {
            return derived()->Execute();
        }
    };

    template <typename Derived, typename ECSBaseType, typename QueryType>
    class SystemBase
    {
        private:
        inline Derived *derived()
        {
            return static_cast<Derived *>(this);
        }
        protected:
        ECSBaseType *ecs_;
        QueryType *query_;
        std::set<entity_id_t> entities_;

        public:
        SystemBase(ECSBaseType *ecs, QueryType *query)
            : ecs_(ecs), query_(query)
        {
            //we don't populate entities_ here, it will be done when the system executes
        }

        std::set<entity_id_t> &Entities()
        {
            return query_->Execute();
        }
    };
}
#endif