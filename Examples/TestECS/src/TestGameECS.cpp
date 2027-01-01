#include "myriad.h"
#include "TestGameECS.h"
#include "common.h" //save and load

#define MOVEAMOUNT 15.0f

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

    //Load a texture to see if this fixes the problem.
     Myriad::Texture2D tex = assets.GetTexture("shared/res/spritesheet.png");
    // MYR_TRACE("Tex is %d: %x\n", tex->GetID(), tex->GetDataPtr());
    textures[0] = tex.GetID();


    //Load font(s)
    Myriad::Font fnt = assets.GetFont("shared/res/dejavu.fnt");
    fonts[0] = fnt.GetID();
    MYR_TRACE("Font is %d: %x\n", fonts[0], fnt.GetDataPtr());

    events.Subscribe<TestGameECS>((Myriad::EventPrimaryType_t)1, (Myriad::EventSubType_t)1, this, &TestGameECS::MyCallback);
    
    MYR_TRACE("creating ValueEntity");

    int max_entities = 100;
    ValueEntity *entities[max_entities];

    for (int i = 0; i < max_entities; ++i)
    {
        auto entity = GameEntity::Create<ValueEntity>();
        if (entity)
        {
            entities[i] = static_cast<ValueEntity *>(entity);
            // Place at a random x and y on the screen
            entity->GetComponent<Position>()->x = static_cast<float>(rand() % 800);
            entity->GetComponent<Position>()->y = static_cast<float>(rand() % 600);

            entity->GetComponent<SpriteImage>()->texture = textures[0];
            entity->GetComponent<SpriteRect>()->rect = {{0, 0}, {78, 108}};
            std::strcpy(entity->GetComponent<Text>()->text, "1");
            entity->GetComponent<Text>()->colour = {255, 255, 255, 255};
            entity->GetComponent<Text>()->font_index = 0; //see above
            entity->GetComponent<ValueComponent>()->value = i;
        }
    }

    for (int i = 0; i < max_entities; ++i)
    {
        if (entities[i] && !entities[i]->GetComponent<Parent>())
        {
            //pick a random entity to be the parent
            int parent_index = rand() % max_entities;
            while (parent_index == i || !entities[parent_index])
            {
                parent_index = rand() % max_entities;
            }
            entities[parent_index]->AddChild(entities[i]);
        }
    }


    /*
    auto entity = GameEntity::Create<ValueEntity>();

    if (entity)
    {
        entity->GetComponent<Position>()->x = 200.0f;
        entity->GetComponent<Position>()->y = 200.0f;
        entity->GetComponent<SpriteImage>()->texture = textures[0];
        entity->GetComponent<SpriteRect>()->rect = {{0, 0}, {78, 108}};
        std::strcpy(entity->GetComponent<Text>()->text, "Hi");
        entity->GetComponent<Text>()->colour = {255, 255, 255, 255};
        entity->GetComponent<Text>()->font_index = 0; //see above
        entity->GetComponent<ValueComponent>()->value = 1;
    }

    auto entity2 = GameEntity::Create<ValueEntity>();
    if (entity2)
    {
        entity2->GetComponent<Position>()->x = 400.0f;
        entity2->GetComponent<Position>()->y = 400.0f;
        entity2->GetComponent<SpriteImage>()->texture = textures[0];
        entity2->GetComponent<SpriteRect>()->rect = {{0, 0}, {78, 108}};
        std::strcpy(entity2->GetComponent<Text>()->text, "1");
        entity2->GetComponent<Text>()->colour = {255, 255, 255, 255};
        entity2->GetComponent<Text>()->font_index = 0; //see above
        entity2->GetComponent<ValueComponent>()->value = 1;
    }
    
    // Set parent.
    MYR_TRACE("Setting entity2 as child of entity");
    MYR_TRACE("Entity ID: %zu, Child ID: %zu", entity->GetID(), entity2->GetID());  
    MYR_TRACE("Entity pointer: %p, Child pointer: %p", entity ? entity : 0, entity2 ? entity2 : 0);
    entity->AddChild(entity2);
    */

    MYR_TRACE("ValueEntity created");
    //entity_id_t i = entityManager->CreateEntity<GameEntity>();
    //MYR_TRACE("Created entity with ID %d", i);
    //entityManager->AddComponent<Position>(i, Position{200.0f, 200.0f});
    //entityManager->AddComponent<Text>(i, Text{"Hello, World!", {255, 255, 255, 255}, 0});
    
    queries["value"] = new Query(ecs);
    queries["value"]->Reset().With<Position>().With<ValueComponent>().With<Text>();
    MYR_TRACE("Value query created");

    queries["sprite"] = new Query(ecs);
    queries["sprite"]->Reset().With<Position>().With<SpriteImage>().With<SpriteRect>();
    MYR_TRACE("Sprite query created");

    queries["parent"] = new Query(ecs);
    queries["parent"]->Reset().With<Position>().With<Parent>();
    MYR_TRACE("Parent query created");

    ValueTextRenderSystem *vtrs = new ValueTextRenderSystem(ecs, queries["value"]);
    systems["value"] = vtrs;
    MYR_TRACE("ValueTextRenderSystem created");
    
    SpriteRenderSystem *srs = new SpriteRenderSystem(ecs, queries["sprite"]);
    systems["sprite"] = srs;
    MYR_TRACE("SpriteRenderSystem created");

    ValueParentSystem *vps = new ValueParentSystem(ecs, queries["parent"]);
    systems["parent"] = vps;
    MYR_TRACE("ValueParentSystem created");
}

void TestGameECS::Render()
{
    float dt = engine_.GetFrameElapsedMS() / 1000.0f;
    engine_.Renderer().ClearBackground({128, 128, 128, 255});
    // Render sprites
    SpriteRenderSystem *srs = static_cast<SpriteRenderSystem*>(systems["sprite"]);
    if (srs)
        srs->Render(dt, engine_.Renderer(), textures);
    // Then text
    ValueTextRenderSystem *vtrs = static_cast<ValueTextRenderSystem*>(systems["value"]);
    if (vtrs)
        vtrs->Render(dt, engine_.Renderer(), fonts);
    
}

void TestGameECS::Update()
{
    float dt = engine_.GetFrameElapsedMS() / 1000.0f;
    ValueParentSystem *vps = static_cast<ValueParentSystem*>(systems["parent"]);
    if (vps)
    {
        vps->Update(dt);
    }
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
