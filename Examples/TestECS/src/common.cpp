#include "common.h"

bool LoadConfig(std::string config_path,
                Myriad::GameEngineConfig &config)
{
  bool loaded = false;
  if (std::filesystem::exists(config_path))
  {
    std::ifstream config_file(config_path);
    std::stringstream config_stream;
    config_stream << config_file.rdbuf();

    s8::Serialiser s;
    s8::PlaintextCodec codec;
    // Create the serialiser state
    s8::CodecResult res = s.Deserialise(config_stream.str(), codec);
    if (!res.Ok())
    {
      MYR_ERROR("Failed to deserialise config from file using s8::Serialiser: (%d): %s", res.status, res.error_message.c_str());
    }
    else if (!s.ReadObject(s.GetRootID(), config))
    {
      const s8::SerialiserResult &result = s.GetLastResult();
      MYR_ERROR("Failed to load config from file using s8::Serialiser: %s", result.error_message.c_str());
    }
    else
    {
      loaded = true;
    }

    /*
    auto res = s8::DeserialiseText<Myriad::GameEngineConfig>(config_str, config);
    if (res)
    {
      MYR_INFO("Loaded config from file.");
      return;
    }
    else
    {
      MYR_ERROR("Failed to load config from file: %s", res.GetError().message.c_str());
    }*/
  }
  else
  {
    MYR_WARN("Config file not found");
  }
  return loaded;
}

bool SaveConfig(std::string config_path,
                Myriad::GameEngineConfig &config)
{
  s8::Serialiser s;
  s8::PlaintextCodec codec;
  codec.SetOptions({.pretty_print = true});
  std::string config_out;
  s.WriteObject(s.GetRootID(), config);
  s8::CodecResult res = s.Serialise(codec, config_out);
  if (res.Ok())
  {
    std::ofstream config_file(config_path);
    config_file << config_out;
    return true;
  }
  else
  {
    MYR_ERROR("Failed to serialise config to file using s8::Serialiser: %s", res.error_message.c_str());
    return false;
  }
}