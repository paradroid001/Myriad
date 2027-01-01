#include "asset/FontProviderRaylib.h"
#include "io/Logging.h"
#include "raylib.h"
#include <string>

namespace Myriad
{
    FontProviderRaylib::FontProviderRaylib(IAssetManager *asset_manager)
        : FontProvider(asset_manager)
    {
    }

    FontProviderRaylib::~FontProviderRaylib() {}

    bool FontProviderRaylib::Init() { return true; }

    bool FontProviderRaylib::Shutdown()
    {
        MYR_CORE_INFO("FontProviderRaylib: Shutting down.");
        int count = 0;
        // Unload all the raylib fonts
        while (!fonts_.empty())
        {
            auto it = fonts_.begin();
            // Unload by id, returns false if font didnt exist
            if (Unload(it->first))
            count += 1;
        }
        fonts_.clear();
        MYR_CORE_INFO(
            "FontProviderRaylib: shutdown complete, %d fonts unloaded", count);
        return true;
    }

    AssetID_t FontProviderRaylib::Load(const std::string path)
    {
        AssetID_t newid = MYRIAD_INVALID_ID;
        ::Font font_ = LoadFont(path.c_str());
        //Raylib falls back to the default font if the load failed.
        //So check against that:
        if (font_.texture.id == ::GetFontDefault().texture.id)
        {
            MYR_CORE_ERROR("FontProviderRaylib: Failed to load font %s", path.c_str());
        }
        else
        {
            MYR_CORE_INFO("FontProviderRaylib: Loaded font %s", path.c_str());
            //Get a new id
            newid = asset_manager_->GenerateID();
            //Store the font
            fonts_[newid] = font_;
            // Store the font asset.
            font_assets_[newid] = Font(newid, path, static_cast<void *>(&fonts_[newid]));
            
        }
        return newid;
    }

    bool FontProviderRaylib::Unload(AssetID_t id)
    {
        if (fonts_.count(id) == 1)
        {
            ::Font font = fonts_[id];
            ::UnloadFont(font);
            MYR_CORE_TRACE("Unloaded font %d", id);
            fonts_.erase(id);
            font_assets_.erase(id);
            return true;
        }
        // The font didn't exist
        return false;
    }

    Font *FontProviderRaylib::GetAsset(AssetID_t id)
    {
        if (fonts_.count(id) == 1)
        {
            return &font_assets_[id];
        }
        MYR_CORE_ERROR("Font with id %d not found", id);
        return nullptr;
    }

    void *FontProviderRaylib::GetFontPtr(AssetID_t id)
    {
        if (fonts_.count(id) == 1)
        {
            ::Font *f = &fonts_[id];
            return static_cast<void *>(f);
        }
        MYR_CORE_ERROR("Font with id %d not found", id);
        return nullptr;
    }
} // namespace Myriad
