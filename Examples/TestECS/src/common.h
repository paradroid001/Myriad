#ifndef _TEST_ECS_COMMON_H_
#define _TEST_ECS_COMMON_H_

#include "myriad.h"
#include <fstream>
#include <filesystem>

class MyEvent : public Myriad::Event
{
public:
  // TODO: So this is a major inconvenience: having to redefine the constructor.
  MyEvent(Myriad::EventPrimaryType_t p, Myriad::EventSubType_t s) : Myriad::Event(p, s) {}
  int age;
  char name[10];
};

struct Position
{
  float x;
  float y;
};

struct Movement
{
  float x;
  float y;
};

struct TestRect
{
  float w;
  float h;
  Myriad::MyrColour color;
};

struct Text
{
  std::string text;
  Myriad::MyrColour colour;
  unsigned int font_index;
};

// Define animations for something.
struct SpriteSheetAnimations
{
  Myriad::Texture2D tex_asset;
  Myriad::Vector2i dim_sheet_frames; // sheet dimensions
  Myriad::Vector2i dim_frame;        // frame dimensions
  uint8_t frames_up[3];
  uint8_t frames_down[3];
  uint8_t frames_left[3];
  uint8_t frames_right[3];
  float animation_speed; // seconds

  enum class AnimationType
  {
    UP = 0,
    DOWN = 1,
    LEFT = 2,
    RIGHT = 3
  };
  SpriteSheetAnimations()
  {
  }

  SpriteSheetAnimations(Myriad::Texture2D tex, Myriad::Vector2i frames, float fps) : tex_asset(tex)
  {
    animation_speed = 1.0f / fps;
    dim_sheet_frames = frames;
    dim_frame.x = tex_asset.texture_dimensions.x / frames.x;
    dim_frame.y = tex_asset.texture_dimensions.y / frames.y;
  }
};

struct SpriteAnimation
{
  uint8_t animation_index;                             // which animation sheet?
  SpriteSheetAnimations::AnimationType animation_type; // which animation?
  float timer;
};

bool LoadConfig(std::string config_path,
                Myriad::GameEngineConfig &config);
bool SaveConfig(std::string config_path,
                Myriad::GameEngineConfig &config);
#endif // _TEST_ECS_COMMON_H_