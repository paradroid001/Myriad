#ifndef GAMEENTITY_H
#define GAMEENTITY_H

#include "ECS.h"  //For entity_id
#include "ECS2.h" //for a concrete ECS type - include ECS3 if you want.
#include "s8.h"   //Myriad serialisation header

#include "UtilTypes.h" //For utility types like MYR_CRITICAL

using entity_id_t = ECSTech::entity_id_t;
using ECS = ECS2::ECS2;


class GameEntityManager;


class GameEntity
{
    friend class GameEntityManager;

    protected:
        //protected contructor so you must use create functions.
        GameEntity(entity_id_t id, const std::string &name);

        bool enabled_ = false;
        entity_id_t id_ = static_cast<entity_id_t>(-1); //invalid value
        std::string name_ = "GameEntity";
        //Manager, Parent, and Children
        static std::shared_ptr<GameEntityManager> s_manager_;
        GameEntity *parent_ = nullptr;
        //TODO this is going to realloc a lot.
        std::vector<GameEntity> children_;

    public:
        virtual ~GameEntity();

        entity_id_t GetID() const { return id_; }

        // Gameobjects are equal if their ids are the same
        // If they have the same id but are somehow different,
        // something has gone wrong.
        bool operator==(const GameEntity& other) const
        {
            if (id_ == other.id_)
            {
                // Just an extra check to ensure that if two entities have the same id,
                // they are actually the same object in memory.
                assert(this == &other);
            }
            return id_ == other.id_;
        }

        bool operator!=(const GameEntity& other) const
        {
            return !(*this == other);
        }

        bool Enable();
        bool Disable();
        bool AddChild(GameEntity *child);
        bool RemoveChild(GameEntity *child);
        bool SetParent(GameEntity *parent);
        //These can't be virtual.
        template <typename ComponentType>
        bool AddComponent(const ComponentType &component);
        
        template <typename ComponentType>
        bool RemoveComponent(ComponentType &component);
        
        template <typename ComponentType>
        ComponentType *GetComponent();
        
        
        virtual void OnCreate();
        virtual void OnDestroy();
        virtual void OnEnable();
        virtual void OnDisable();
        virtual void OnAddChild(GameEntity *child);
        virtual void OnRemoveChild(GameEntity *child);
        virtual void OnSetParent(GameEntity *parent);

        static void SetManager(GameEntityManager &manager);
        static GameEntity *GetEntity(entity_id_t id);

        // We will define this after the GameEntityManager class 
        // is defined, since it relies on it.
        template <typename EntityType>
        static GameEntity *Create(const std::string &name="GameEntity");
        static bool Destroy(entity_id_t id);
        static bool Destroy(GameEntity *entity);

        // Serialisation Methods
        static std::string TypeName() { return "GameEntity"; }
        static bool Serialise(const GameEntity &obj, s8::Serialiser &s,
                              s8::Serialiser::NodeID_t id);
        static bool Deserialise(GameEntity &obj, s8::Serialiser &s,
                                s8::Serialiser::NodeID_t id);
};


// The ECS Type is templated so we can swap out the underlying ECS implementation if needed.
template <typename ECSType>
class GameEntityManagerBase
{
    protected:
        ECSType &ecs_;
        std::unordered_map<entity_id_t, GameEntity*> entities_;
        
    public:
        // Implementation of GameEntityManager goes here
        GameEntityManagerBase(ECSType &ecs)
                : ecs_(ecs)
            {}
         ~GameEntityManagerBase(){}
        ECSType &GetECS(){return ecs_;}
};

class GameEntityManager : public GameEntityManagerBase<ECS>
{
    public:
        GameEntityManager(ECS &ecs) : GameEntityManagerBase<ECS>(ecs)
        {
            // When this manager constructs,
            // we set it as the manager for the GameEntity class.
            GameEntity::SetManager(*this);
        }
        virtual ~GameEntityManager(){};

        template <typename EntityType>
        entity_id_t CreateEntity(const std::string &name="GameEntity")
        {
            entity_id_t id = ecs_.CreateEntity();
            //Should not add if id is already in the map.
            if (ecs_.IsValidID(id))
            {
                if (entities_.find(id) == entities_.end())
                {
                    entities_.emplace(id, new EntityType(id, name));
                }
                else
                {
                    MYR_CRITICAL("Entity with ID %d already exists in the manager.", id);
                }
            }
            else
            {
                MYR_CRITICAL("Failed to create entity (ECS), returned invalid ID %d.", id);
            }
            return id;
        }
        
        // Destroys a GameEntity and the underlying ECS entity.
        // Unaware of parents or children, or OnDestroy callbacks,
        // This logic is handled by the GameEntity class.
        bool DestroyEntity(entity_id_t id)
        {
            auto it = entities_.find(id);
            if (it != entities_.end())
            {
                delete it->second;
                entities_.erase(it);
                ecs_.RemoveEntity(id);
                return true;
            }
            // It wasn't found.
            return false;
        }
        
        // This was a templated function, so you could
        // get a specific type of entity if needed.
        // But I opted out. Perhaps it could be added later if needed.
        //template <typename EntityType>
        GameEntity *GetEntity(entity_id_t id)
        {
            auto it = entities_.find(id);
            if (it != entities_.end())
            {
                //return static_cast<EntityType*>(it->second);
                return it->second;
            }    
            return nullptr;
        };

        template <typename ComponentType>
        void AddComponent(entity_id_t id, const ComponentType &component)
        {
            auto it = entities_.find(id);
            if (it != entities_.end())
            {
                // We don't actually need GameEntity at all,
                // since they share the same ids, we can just forward on
                // the id we were passed.
                // If the entity was found, the implication is that the
                // ecs is in sync and the id is valid for both.
                //GameEntity *entity = it->second;
                ecs_.AddComponent<ComponentType>(id, component);
            }
        }

        template <typename ComponentType>
        void RemoveComponent(entity_id_t id, ComponentType &component)
        {
            auto it = entities_.find(id);
            if (it != entities_.end())
            {
                ecs_.RemoveComponent<ComponentType>(id, component);
            }
        }

        template <typename ComponentType>
        ComponentType *GetComponent(entity_id_t id)
        {
            auto it = entities_.find(id);
            if (it != entities_.end())
            {
                // It's really important to check
                // HasComponent FIRST before asking the
                // ECS for the component: I have known 
                // ECS2 to just return some dodgy non-null
                // value if the component wasn't present
                if (ecs_.HasComponent<ComponentType>(id))
                    return ecs_.GetComponent<ComponentType>(id);
            }
            return nullptr;
        }
};

template <typename EntityType>
GameEntity *GameEntity::Create(const std::string &name)
{
    MYR_TRACE("Creating entity of type %s with name %s", EntityType::TypeName().c_str(), name.c_str());
    if (s_manager_)
    {
        entity_id_t id = s_manager_->CreateEntity<EntityType>(name);
        auto entity_ptr = GameEntity::GetEntity(id);
        if (entity_ptr)
            entity_ptr->OnCreate();
        return entity_ptr;
    }
    return nullptr;
}

        template <typename ComponentType>
        bool GameEntity::AddComponent(const ComponentType &component)
        {
            if (s_manager_)
            {
                s_manager_->AddComponent<ComponentType>(id_, component);
                return true;
            }
            return false;
        }
        template <typename ComponentType>
        bool GameEntity::RemoveComponent(ComponentType &component)
        {
            if (s_manager_)
            {
                s_manager_->RemoveComponent<ComponentType>(id_, component);
                return true;
            }
            return false;
        }

        template <typename ComponentType>
        ComponentType *GameEntity::GetComponent()
        {
            if (s_manager_)
            {
                return s_manager_->GetComponent<ComponentType>(id_);
            }
            return nullptr;
        }

#endif // GAMEENTITY_H