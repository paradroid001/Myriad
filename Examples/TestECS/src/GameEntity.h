#ifndef GAMEENTITY_H
#define GAMEENTITY_H

#include "ECS.h"  //For entity_id
#include "s8.h"   //Myriad serialisation header

class IGameEntityManager;

class GameEntity
{
    protected:
        //protected contructor so you must use create functions.
        GameEntity(const std::string &name, IGameEntityManager &manager);
        //Delete the other constructors
        GameEntity(const GameEntity &other) = delete;
        GameEntity &operator=(const GameEntity &other) = delete;
        GameEntity(GameEntity &&other) = delete;
        GameEntity &operator=(GameEntity &&other) = delete;


        //Children and enabled state
        IGameEntityManager &manager_;
        GameEntity *parent_ = nullptr;
        std::vector<GameEntity> children_;
        bool enabled_ = false;
        std::string name_ = "GameEntity";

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

using entity_id_t = ECSTech::entity_id_t;

class IGameEntityManager
{
    public:
        virtual ~IGameEntityManager() = default;
        virtual entity_id_t CreateEntity(const std::string &name="GameEntity"){return static_cast<entity_id_t>(-1);}
        virtual bool RemoveEntity(entity_id_t id){return false;}
        virtual GameEntity *GetEntity(entity_id_t id){return nullptr;};
};

template <typename ECSType>
class GameEntityManager : public IGameEntityManager
{
    protected:
        ECSType &ecs_;
        std::unordered_map<typename ECSTech::entity_id_t, GameEntity> entities_;
    public:
        
        // Implementation of GameEntityManager goes here
        GameEntityManager(ECSType &ecs)
                : ecs_(ecs)
            {}
};

#endif // GAMEENTITY_H