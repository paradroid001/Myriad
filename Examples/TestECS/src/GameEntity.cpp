#include "GameEntity.h"


//Protected constructor, only GameEntityManager will be able to construct
GameEntity::GameEntity(const entity_id_t id, const std::string &name)
    : id_(id), name_(name)
{}

GameEntity::~GameEntity() {}

// The game entity manager shared pointer instance.
std::shared_ptr<GameEntityManager> GameEntity::s_manager_ = nullptr;


bool GameEntity::Enable() { return false; }
bool GameEntity::Disable() { return false; }
bool GameEntity::AddChild(GameEntity *child)
{
    // Not an object
    if (child == nullptr)
        return false;
    // Already a child of this parent
    if (child->parent_ == this)
        return false;
    // Handles removing from old parent and adding to this parent.
    child->SetParent(this); 
    OnAddChild(child);
    return true;
}
bool GameEntity::RemoveChild(GameEntity *child)
{
    if (child == nullptr)
        return false;
    if (child->parent_ != this)
        return false;
    
    auto it = std::find(children_.begin(), children_.end(), *child);
    if (it != children_.end())
    {
        children_.erase(it);
        OnRemoveChild(child);
    }
    child->SetParent(nullptr);
    return true;
}

// Sets a new parent for this entity,
// removing it from its current parent if necessary.
// You can set a null parent.
bool GameEntity::SetParent(GameEntity *parent)
{
    if (parent_ == parent)
        return false;
    if (parent_ != nullptr)
        parent_->RemoveChild(this);
    //Must not change parent before the removechild()
    parent_ = parent;
    if (parent_)
        parent_->children_.emplace_back(*this);
    OnSetParent(parent_);
    return true;
}
void GameEntity::OnCreate() {}
void GameEntity::OnDestroy() {}
void GameEntity::OnEnable() {}
void GameEntity::OnDisable() {}
void GameEntity::OnAddChild(GameEntity *child) {}
void GameEntity::OnRemoveChild(GameEntity *child) {}
void GameEntity::OnSetParent(GameEntity *parent) {}

/* Static Construction and Deconstruction */
void GameEntity::SetManager(GameEntityManager &manager)
{
    s_manager_ = std::make_shared<GameEntityManager>(manager);
}

GameEntity *GameEntity::GetEntity(entity_id_t id)
{
    if (s_manager_)
        return s_manager_->GetEntity(id);
    return nullptr;
}

// Create is in the header, since it is templated.

// Destroys, but is parent and child aware, and calls calbacks.
bool GameEntity::Destroy(entity_id_t id)
{
    if (s_manager_)
    {
        GameEntity *entity = s_manager_->GetEntity(id);
        if (entity)
        {
            for (auto &child : entity->children_)
            {
                Destroy(child.id_);
            }
            if (entity->parent_)
                entity->parent_->RemoveChild(entity);  
            entity->OnDestroy();

            //TODO this might need to be scheduled,
            // and we may just need to mark this entity for
            //destruction.
            return s_manager_->DestroyEntity(id);
        }
    }
    return false;
}

bool GameEntity::Destroy(GameEntity *entity)
{
    if (entity)
        return Destroy(entity->id_);
    return false;
}

/* Serialisation */
bool GameEntity::Serialise(const GameEntity &obj, s8::Serialiser &s,
                           s8::Serialiser::NodeID_t id)
{
    return true;
}

bool GameEntity::Deserialise(GameEntity &obj, s8::Serialiser &s,
                             s8::Serialiser::NodeID_t id)
{
    return true;
    
}

