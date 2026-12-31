#include "myriad.h"
#include "TestGameECS.h"
#include "common.h" //save and load

#define MOVEAMOUNT 15.0f

TestGameECS::TestGameECS()
{
    MYR_TRACE("TestGameECS constructor called");
}

TestGameECS::~TestGameECS()
{
    MYR_TRACE("TestGameECS destructor called");
}

void TestGameECS::MyCallback(Myriad::Event *e)
{
    MyEvent *me = static_cast<MyEvent *>(e);
    // This trace is slow on emscripten
    MYR_TRACE("Event callback triggered, name= %s, age= %d", me->name, me->age);
}

void TestGameECS::Init(Myriad::GameEngineConfig &config)
{
  std::string config_path = "shared/res/config.s8";
  if (!LoadConfig(config_path, config))
  {
    MYR_INFO("Loading config defaults");
    config.framerate = 60;
    config.window_config.resizable = true;
    config.window_config.resolution = {800, 600};
    // fullscreen doesn't seem to matter on emscripten
    config.window_config.fullscreen = false;
    config.window_config.vsync = true;
    // Serialise the current config back to the file
    SaveConfig(config_path, config);
  }
  //Either way you loaded the config.
  ecs = new ECS();
  entityManager = new GameEntityManager<ECS>(*ecs);
}

void TestGameECS::Start()
{
    MYR_TRACE("TestGameECS Start called");
    events.Subscribe<TestGameECS>((Myriad::EventPrimaryType_t)1, (Myriad::EventSubType_t)1, this, &TestGameECS::MyCallback);
    
    // This is bad.
    entity_id_t i = entityManager->CreateEntity();
    MYR_TRACE("Entity id = %d", i);
}

void TestGameECS::Render()
{
    MYR_TRACE("TestGameECS Render called");
}

void TestGameECS::Update()
{
    MYR_TRACE("TestGameECS Update called");
}

void TestGameECS::PostUpdate()
{
    MYR_TRACE("TestGameECS PostUpdate called");
}

void TestGameECS::Shutdown()
{
    MYR_TRACE("TestGameECS Shutdown called");
    //TODO here you would unsubscribe from the event we subbed to.
    // but this is unimplimented currently
    events.Unsubscribe();

    if (entityManager)
        delete entityManager;
    if (ecs)
        delete ecs;
    ecs = nullptr;
    entityManager = nullptr;
}
