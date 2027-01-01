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
  ecs = new ECS(8192);
  entityManager = new GameEntityManager(*ecs);
}

void TestGameECS::Start()
{
    MYR_TRACE("TestGameECS Start called");

    //Load a texture to see if this fixes the problem.
     Myriad::Texture2D tex = assets.GetTexture("shared/res/spritesheet.png");
    textures[0] = tex.GetID();
    //Load font(s)
    Myriad::Font fnt = assets.GetFont("shared/res/dejavu.fnt");
    fonts[0] = fnt.GetID();

    events.Subscribe<TestGameECS>((Myriad::EventPrimaryType_t)1, (Myriad::EventSubType_t)1, this, &TestGameECS::MyCallback);
    
    int max_entities = 50;
    auto sprite_dimensions = Myriad::Vector2(78, 108);
    int columns[4] = {1, 4, 7, 10};
    int rows[2] = {0, 4};

    ValueEntity *entities[max_entities];

    for (int i = 0; i < max_entities; ++i)
    {
        //pick a random column and a random row
        int col = columns[rand() % 4];
        int row = rows[rand() % 2];

        auto entity = GameEntity::Create<ValueEntity>();
        if (entity)
        {
            entities[i] = static_cast<ValueEntity *>(entity);
            // Place at a random x and y on the screen
            entity->GetComponent<Position>()->x = static_cast<float>(Myriad::MyrRandom::Float(0, engine_.GetScreenSize().x));
            entity->GetComponent<Position>()->y = static_cast<float>(Myriad::MyrRandom::Float(0, engine_.GetScreenSize().y));

            entity->GetComponent<SpriteImage>()->texture = textures[0];
            entity->GetComponent<SpriteRect>()->rect = {{col*sprite_dimensions.x, row*sprite_dimensions.y}, {sprite_dimensions.x, sprite_dimensions.y}};
            std::strcpy(entity->GetComponent<Text>()->text, "1");
            entity->GetComponent<Text>()->colour = {255, 255, 255, 255};
            entity->GetComponent<Text>()->font_index = 0; //see above
            entity->GetComponent<ValueComponent>()->value = i;
        }
    }

    //Single pass looking for entities without a parent
    // and assign them a random parent
    for (int i = 0; i < max_entities/2; ++i)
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

    for (int i = 0; i < max_entities; ++i)
    {
        //Find entities with no parent, assign them the wanderer component
        if (entities[i] && (nullptr == entities[i]->GetComponent<Parent>()))
        {
            MYR_TRACE("Assigning Wanderer component to entity %d", i);
            Position *pos = entities[i]->GetComponent<Position>();
            // Initialize the wanderer's destination to its current position,
            // forcing it to choose a new point.
            entities[i]->AddComponent<Wanderer>(Wanderer(Myriad::Vector2(pos->x, pos->y)));
        }
    }

    queries["value"] = new Query(ecs);
    queries["value"]->Reset().With<Position>().With<ValueComponent>().With<Text>();

    queries["sprite"] = new Query(ecs);
    queries["sprite"]->Reset().With<Position>().With<SpriteImage>().With<SpriteRect>();

    queries["parent"] = new Query(ecs);
    queries["parent"]->Reset().With<Position>().With<Parent>();

    ValueTextRenderSystem *vtrs = new ValueTextRenderSystem(ecs, queries["value"]);
    systems["value"] = vtrs;
    
    SpriteRenderSystem *srs = new SpriteRenderSystem(ecs, queries["sprite"]);
    systems["sprite"] = srs;

    ValueParentSystem *vps = new ValueParentSystem(ecs, queries["parent"]);
    systems["parent"] = vps;
    
    queries["wanderer"] = new Query(ecs);
    queries["wanderer"]->Reset().With<Position>().With<Wanderer>();

    WandererSystem *ws = new WandererSystem(ecs, queries["wanderer"]);
    systems["wanderer"] = ws;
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

    engine_.Renderer().DrawText(fonts[0], "Test Game ECS", {10, 10}, 20, {255, 255, 255, 255});
    engine_.Renderer().DrawText(fonts[0], "Frame Time: " + std::to_string(dt), {10, 40}, 20, {255, 255, 255, 255});
    
}

void TestGameECS::Update()
{
    float dt = engine_.GetFrameElapsedMS() / 1000.0f;
    //Parentless wander
    WandererSystem *ws = static_cast<WandererSystem*>(systems["wanderer"]);
    if (ws)
    {
        ws->Update(dt, engine_);
    }
    //Children follow their parents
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
