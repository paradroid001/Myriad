#include "GameEntity.h"

//Protected constructor, only GameEntityManager will be able to construct
GameEntity::GameEntity(const entity_id_t id, const std::string &name, GameEntityManager &manager)
    : id_(id), name_(name), manager_(manager)
{}

GameEntity::~GameEntity() {}

bool GameEntity::AddChild(GameEntity &child) { return false; }
bool GameEntity::RemoveChild(GameEntity &child) { return false; }
bool GameEntity::Enable() { return false; }
bool GameEntity::Disable() { return false; }

void GameEntity::OnCreate() {}
void GameEntity::OnDestroy() {}
void GameEntity::OnEnable() {}
void GameEntity::OnDisable() {}
void GameEntity::OnAddChild(GameEntity &child) {}
void GameEntity::OnRemoveChild(GameEntity &child) {}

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