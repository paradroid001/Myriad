#ifndef _TEST_ENTITYECS_H_
#define _TEST_ENTITYECS_H_

#include <sstream>
#include "myriad.h"

#include "GameEntity.h"
#include "ECS2.h"
#define MAX_OBJECTS 200
#include "common.h"

using System = ECS2::System;
using Query = ECS2::Query;
using ECS = ECS2::ECS2;

//Renders text, expects items to have a position and text component
class TextRenderSystem : public System
{
    using System::System; //inherited constructor
    public:
    void Render(float dt, Myriad::IRenderer &renderer, Myriad::AssetID_t fonts[5])
    {
        for (auto entity : QEntities())
        {
            auto pos = ecs_->GetComponent<Position>(entity);
            auto txt = ecs_->GetComponent<Text>(entity);
            Myriad::AssetID_t font_asset_id = fonts[txt->font_index];
            renderer.DrawText(font_asset_id, "This is sample text", {pos->x, pos->y}, 40, txt->colour);
        }
    }
};

class TestGameECS : public Myriad::MyrGameApplication
{
    protected:
        GameEntityManager *entityManager;
        ECS *ecs;
        Myriad::Asset* fonts[5];
        Myriad::Asset* textures[5];
        Myriad::EventSystem events;
        std::unordered_map<std::string, Query *> queries;
        std::unordered_map<std::string, System *> systems;

    public:
        TestGameECS();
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