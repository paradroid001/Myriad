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
  entityManager = new GameEntityManager(*ecs);
}

void TestGameECS::Start()
{
    MYR_TRACE("TestGameECS Start called");
    //Load font(s)
    fonts[0] = assets.GetFont("shared/res/dejavu.fnt");
    fonts[1] = assets.GetFont("shared/res/dejavu.fnt");
    MYR_TRACE("Font is %d: %x\n", fonts[0]->GetID(), fonts[0]->GetDataPtr());
    MYR_TRACE("Font is %d: %x\n", fonts[1]->GetID(), fonts[1]->GetDataPtr());

    events.Subscribe<TestGameECS>((Myriad::EventPrimaryType_t)1, (Myriad::EventSubType_t)1, this, &TestGameECS::MyCallback);
    
    entity_id_t i = entityManager->CreateEntity<GameEntity>();
    entityManager->AddComponent<Position>(i, Position{200.0f, 200.0f});
    entityManager->AddComponent<Text>(i, Text{"Hello, World!", {255, 255, 255, 255}, 0});

    /*
    Query *q = new Query(ecs);
    q->Reset().With<Position>().With<Text>();
    queries["text"] = q;
    TextRenderSystem *trs = new TextRenderSystem(ecs, q);
    systems["text"] = trs;
    */
}

void TestGameECS::Render()
{
    //float dt = engine_.GetFrameElapsedMS() / 1000.0f;
    engine_.Renderer().ClearBackground({128, 128, 128, 255});
    engine_.Renderer().DrawCircle({300, 400}, 50, {255, 0, 255, 255}); // green circle

    //TextRenderSystem *trs = static_cast<TextRenderSystem*>(systems["text"]);
    //trs->Render(dt, engine_.Renderer(), fonts);
    std::string elapsed = std::to_string(engine_.GetFrameElapsedMS());
    //engine_.Renderer().DrawText(assets.GetFont("shared/res/dejavu.fnt")->GetID(), elapsed, {300.0f, 300.0f}, 40, {255,255,255,255});
    engine_.Renderer().DrawText(fonts[1]->GetID(), "abcdefg", {400.0f, 400.0f}, 32, {255,255,255,255});
    
}

void TestGameECS::Update()
{
    //MYR_TRACE("TestGameECS Update called");
}

void TestGameECS::PostUpdate()
{
    //MYR_TRACE("TestGameECS PostUpdate called");
    events.ProcessEvents();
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
