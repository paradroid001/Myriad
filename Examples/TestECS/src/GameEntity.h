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
        GameEntity(const entity_id_t id, const std::string &name, GameEntityManager &manager);
        //Delete the other constructors
        GameEntity(const GameEntity &other) = delete;
        GameEntity &operator=(const GameEntity &other) = delete;
        GameEntity(GameEntity &&other) = delete;
        GameEntity &operator=(GameEntity &&other) = delete;


        bool enabled_ = false;
        entity_id_t id_ = static_cast<entity_id_t>(-1);
        std::string name_ = "GameEntity";
        //Manager, Parent, and Children
        GameEntityManager &manager_;
        GameEntity *parent_ = nullptr;
        //TODO this is going to realloc a lot.
        std::vector<GameEntity> children_;

    public:
        virtual ~GameEntity();
        virtual bool AddChild(GameEntity &child);
        virtual bool RemoveChild(GameEntity &child);
        virtual bool Enable();
        virtual bool Disable();

        virtual void OnCreate();
        virtual void OnDestroy();
        virtual void OnEnable();
        virtual void OnDisable();
        virtual void OnAddChild(GameEntity &child);
        virtual void OnRemoveChild(GameEntity &child);

        // Serialisation Methods
        static std::string TypeName() { return "GameEntity"; }
        static bool Serialise(const GameEntity &obj, s8::Serialiser &s,
                              s8::Serialiser::NodeID_t id);
        static bool Deserialise(GameEntity &obj, s8::Serialiser &s,
                                s8::Serialiser::NodeID_t id);
};


template <typename ECSType>
class GameEntityManagerBase
{
    protected:
        ECSType &ecs_;
        using entity_id_t = typename ECSTech::entity_id_t;
        std::unordered_map<entity_id_t, GameEntity*> entities_;
        
    public:
        // Implementation of GameEntityManager goes here
        GameEntityManagerBase(ECSType &ecs)
                : ecs_(ecs)
            {}
        ~GameEntityManagerBase(){}
};

class GameEntityManager : public GameEntityManagerBase<ECS>
{
    public:
        GameEntityManager(ECS &ecs) : GameEntityManagerBase(ecs){}
        virtual ~GameEntityManager(){};

        template <typename EntityType>
        entity_id_t CreateEntity(const std::string &name="GameEntity")
        {
            entity_id_t id = ecs_.CreateEntity();
            //Should not add if id is already in the map.
            if (id != static_cast<entity_id_t>(-1))
            {
                if (entities_.find(id) == entities_.end())
                {
                    entities_.emplace(id, new GameEntity(id, name, *this));
                }
                else
                {
                    MYR_CRITICAL("Entity with ID %d already exists in the manager.", id);
                }
            }
            return id;
        }
        
        bool RemoveEntity(entity_id_t id){return false;}
        
        GameEntity *GetEntity(entity_id_t id)
        {
            auto it = entities_.find(id);
            if (it != entities_.end())
                return it->second;
            return nullptr;
        };

        template <typename ComponentType>
        void AddComponent(entity_id_t id, const ComponentType &component)
        {
            auto it = entities_.find(id);
            if (it != entities_.end())
            {
                GameEntity *entity = it->second;
                ecs_.AddComponent<ComponentType>(entity->id_, component);
            }
        }
};

#endif // GAMEENTITY_H