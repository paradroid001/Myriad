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

class TestGameECS : public Myriad::MyrGameApplication
{
    protected:
        IGameEntityManager *entityManager;
        ECS *ecs;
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