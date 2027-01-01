#ifndef _TEST_ENTITYECS_H_
#define _TEST_ENTITYECS_H_

#include <sstream>
#include <cmath> //std::sqrt

#include "myriad.h"
#include "GameEntity.h"
#include "ECS2.h"
#include "common.h"

#define MAX_OBJECTS 200

using System = ECS2::System;
using Query = ECS2::Query;
using ECS = ECS2::ECS2;



class ValueComponent
{
    public:
        int value;
        ValueComponent(int v) : value(v) {}
};

class SpriteImage
{
    public:
        Myriad::AssetID_t texture;
        SpriteImage(Myriad::AssetID_t tex) : texture(tex) {}
};

class SpriteRect
{
    public:
        Myriad::Rect2D rect;
        SpriteRect(Myriad::Rect2D r) : rect(r) {}
};

class Parent
{
    public:
        entity_id_t parent_id;
        Parent(entity_id_t pid) : parent_id(pid) {}
};

class Wanderer
{
    public:
        Myriad::Vector2 destination;
        Wanderer(Myriad::Vector2 dest) : destination(dest) {}
};

class ValueEntity : public GameEntity
{
    public:
        ValueEntity(entity_id_t id, const std::string &name)
        : GameEntity(id, name) {}

        void OnCreate() override
        {
            AddComponent<Position>(Position{0, 0});
            AddComponent<SpriteImage>(SpriteImage(0));
            AddComponent<SpriteRect>(SpriteRect({{0, 0}, {100, 100}}));
            AddComponent<Text>( {"Default Text",{255, 255, 255, 255}, 0});
            AddComponent<ValueComponent>(ValueComponent(1));
            MYR_TRACE("ValueEntity created");
        }

        void OnAddChild(GameEntity *child) override
        {
            MYR_TRACE("OnAddChild called");
            if (child != nullptr)
            {
                ValueComponent *value_component = GetComponent<ValueComponent>();
                Text *text_component = GetComponent<Text>();
                if (value_component != nullptr && text_component != nullptr)
                {
                    value_component->value += 1;
                    snprintf(text_component->text, sizeof(text_component->text), "Value: %d", value_component->value);
                    MYR_TRACE("Updated text to: %s", text_component->text);
                }
            }
        }
        void OnRemoveChild(GameEntity *child) override
        {
            MYR_TRACE("OnRemoveChild called");
            if (child != nullptr)
            {
                ValueComponent *value_component = GetComponent<ValueComponent>();
                Text *text_component = GetComponent<Text>();
                if (value_component != nullptr && text_component != nullptr)
                {
                    value_component->value -= 1;
                    snprintf(text_component->text, sizeof(text_component->text), "Value: %d", value_component->value);
                    MYR_TRACE("Updated text to: %s", text_component->text);
                }
            }
        }

        void OnSetParent(GameEntity *parent) override
        {
            MYR_TRACE("I am entity %zu and setting parent %p", GetID(), parent ? parent : 0);
            Parent *parentcomp = GetComponent<Parent>();
            MYR_TRACE("Parent component pointer: %p", parentcomp);
            if (parentcomp != nullptr)
            {
                MYR_TRACE("Parent component exists with parent ID: %zu", parentcomp->parent_id);
                if (parent == nullptr)
                {
                    MYR_TRACE("Removing Parent component");
                    RemoveComponent<Parent>(*parentcomp);
                }
                else
                {
                    MYR_TRACE("Setting Parent component with parent ID: %zu", parent->GetID());
                    parentcomp->parent_id = parent->GetID();
                }
            }
            else
            {
                if (parent != nullptr)
                {
                    MYR_TRACE("Adding Parent component with parent ID: %zu", parent->GetID());
                    AddComponent<Parent>({parent->GetID()});
                }
                else
                {
                    MYR_TRACE("No Parent component and parent is nullptr, nothing to do");
                }
            }
        }

        // Serialisation Methods
        static std::string TypeName() { return "ValueEntity"; }
        static bool Serialise(const GameEntity &obj, s8::Serialiser &s,
                              s8::Serialiser::NodeID_t id);
        static bool Deserialise(GameEntity &obj, s8::Serialiser &s,
                                s8::Serialiser::NodeID_t id);
};


//Renders text, expects items to have a position, value, and text component
class ValueTextRenderSystem : public System
{
    using System::System; //inherited constructor
    public:
    void Render(float dt, Myriad::IRenderer &renderer, Myriad::AssetID_t fonts[5])
    {
        for (auto entity : QEntities())
        {
            auto pos = ecs_->GetComponent<Position>(entity);
            auto txt = ecs_->GetComponent<Text>(entity);
            auto val = ecs_->GetComponent<ValueComponent>(entity);
            Myriad::AssetID_t font_asset_id = fonts[txt->font_index];
            renderer.DrawText(font_asset_id, txt->text, {pos->x, pos->y}, 10 + (val->value)/200, txt->colour);
        }
    }
};

class ValueParentSystem : public System
{
    using System::System; //inherited constructor
    public:
    void Update(float dt)
    {
        //MYR_TRACE("ValueParentSystem Update called on %zu entities", QEntities().Execute().size());
        for (auto entity : QEntities())
        {
            auto parentcomp = ecs_->GetComponent<Parent>(entity);
            auto valuecomp = ecs_->GetComponent<ValueComponent>(entity);
            auto poscomp = ecs_->GetComponent<Position>(entity);
            if (parentcomp && valuecomp)
            {
                //move toward your parent but keep distance.
                if (poscomp)
                {
                    auto parent_poscomp = ecs_->GetComponent<Position>(parentcomp->parent_id);
                    if (parent_poscomp)
                    {
                        Myriad::Vector2 parent_position(parent_poscomp->x, parent_poscomp->y);
                        Myriad::Vector2 child_position(poscomp->x, poscomp->y);

                        Myriad::Vector2 direction = parent_position - child_position;
                        float desired_distance = 10.0f; // example distance
                        float distance = direction.Magnitude();
                        if (distance > desired_distance)
                        {
                            float move_amount = (distance - desired_distance) * dt;
                            poscomp->x += direction.x / distance * move_amount;
                            poscomp->y += direction.y / distance * move_amount;
                        }
                    }
                }

            }
        }
    }
};

class SpriteRenderSystem : public System
{
    using System::System; //inherited constructor
    public:
    void Render(float dt, Myriad::IRenderer &renderer, Myriad::AssetID_t textures[5])
    {
        for (auto entity : QEntities())
        {
            auto pos = ecs_->GetComponent<Position>(entity);
            auto sprite = ecs_->GetComponent<SpriteImage>(entity);
            auto rect = ecs_->GetComponent<SpriteRect>(entity);
            //MYR_TRACE("Rendering sprite at position: (%f, %f) with texture ID: %d", pos->x, pos->y, sprite->texture);
            renderer.DrawTexture(sprite->texture, rect->rect, {pos->x, pos->y}, {255, 255, 255, 255});
        }
    }
};

class WandererSystem : public System
{
    using System::System; //inherited constructor
    public:
    void Update(float dt, Myriad::GameEngine &engine)
    {
        for (auto entity : QEntities())
        {
            auto pos = ecs_->GetComponent<Position>(entity);
            auto wanderer = ecs_->GetComponent<Wanderer>(entity);
            if (pos && wanderer)
            {
                // Move towards the wanderer's destination
                Myriad::Vector2 direction = wanderer->destination - Myriad::Vector2{pos->x, pos->y};
                float distance = direction.Magnitude();
                if (distance > 5.0f)//arbitrary threshold to avoid jittering when close to destination
                {
                    float move_amount = dt;
                    pos->x += direction.x  * move_amount;
                    pos->y += direction.y  * move_amount;
                }
                else
                {
                    // Reached destination, pick a new random destination
                    wanderer->destination = {Myriad::MyrRandom::Float(0, engine.GetScreenSize().x), Myriad::MyrRandom::Float(0, engine.GetScreenSize().y)};
                    //MYR_TRACE("Wanderer reached destination, picking a new one: %d, %d", (int)wanderer->destination.x, (int)wanderer->destination.y);
                }
            }
        }
    }
};

class TestGameECS : public Myriad::MyrGameApplication
{
    private:
        GameEntityManager *entityManager;
        ECS *ecs;
        Myriad::AssetID_t fonts[5];
        Myriad::AssetID_t textures[5];
        Myriad::EventSystem events;
        std::unordered_map<std::string, Query *> queries;
        std::unordered_map<std::string, System *> systems;

    public:
        TestGameECS() = default;
        virtual ~TestGameECS();

        void MyCallback(Myriad::Event *event); 

        void Init(Myriad::GameEngineConfig &config) override;
        void Start() override;
        void Render() override;
        void Update() override;
        void PostUpdate() override;
        void Shutdown() override;
};


#endif // _TEST_ENTITYECS_H_